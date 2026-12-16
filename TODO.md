# TODO — Alterações pendentes do GameEngine

Gerado a partir da auditoria de código e arquitetura (5 lentes: correção, desempenho, arquitetura, segurança, build/testes).
Não inclui alterações já feitas; cada item tem arquivo:linha, o que está errado, por que importa e como corrigir.

---

## Fase 1 — Crítico (corrigir primeiro; impedem execução sem crash)

### 1. `src/Engine/Window.cpp:20` — `glfwCreateWindow` sem verificação de NULL
- **Erro:** `create()` ignora o retorno NULL e passa o ponteiro para `glfwSetWindowUserPointer` e o callback. A verificação em `main()` chega tarde demais.
- **Por que importa:** falha na criação da janela (sem display, tamanho inválido) causa segfault dentro de `Window::create`.
- **Corrigir:** logo após `glfwCreateWindow`, adicionar `if (!window) { std::cerr << "Failed to create GLFW window\n"; return; }`, deixando `window = nullptr` para `main()` validar.

### 2. `include/Engine/Scene.h:112` — `mainCamera` desreferenciada sem verificação nula
- **Erro:** `render()` chama `getViewMatrix()`/`getProjectionMatrix()`/`getPosition()` sobre `mainCamera` sem check; `start()` apenas imprime erro e continua.
- **Por que importa:** `render()` sem câmara principal → null-pointer dereference (segfault).
- **Corrigir:** `if (!mainCamera) return;` no início de `Scene::render()`; `start()` registar estado de falha em vez de só logar.

### 3. `include/Engine/Scene.h:133` — Transform da luz desreferenciado sem null check
- **Erro:** `Scene::render()` obtém um `Transform` para cada luz e chama `getPosition()`/`getForward()` sem verificar o ponteiro.
- **Por que importa:** GameObject com `Light` mas sem `Transform` → crash ao construir `context.lights`.
- **Corrigir:** `if (!transform) continue;` após recuperar o Transform da luz.

### 4. `include/OOP/Components/Renderer/MeshRenderer.h:30-32` — guardas ausentes e ponteiro `scene` cru
- **Erro:** `updateUniforms()` desreferencia `transform` e `scene->getMainCamera()` sem null checks; `render()` chama `glUniformMatrix4fv` com `viewLoc`/`projectionLoc` mesmo quando são `-1` (só `transformLoc` é guardado). Ignora `context.view`/`context.projection` e reconsulta a câmera através do ponteiro cru `scene`.
- **Por que importa:** `MeshRenderer` sem cena/câmera principal, ou shader sem view/projection → crash ou matrizes nunca enviadas; ponteiro `scene` pendente → uso após liberação.
- **Corrigir:** guarda `if (!transform || !scene || !scene->getMainCamera()) return;`; `glUniformMatrix4fv` só quando cada localização `!= -1`; usar `context.view`/`context.projection` e remover o ponteiro `scene` armazenado.

### 5. `include/Renderer/Shader.h:15` + `src/Renderer/Shader.cpp:33-36, 49-89` — Shader com programa partido e `ID` não inicializado
- **Erro:** `Shader::ID` não tem inicializador padrão. Se a leitura falhar, o construtor faz `return` precoce com `ID` indeterminado; falhas de compilação/ligação só logam e deixam programa inválido. Sem `isValid()`.
- **Por que importa:** shader com caminho errado ou erro de sintaxe → `glUseProgram(ID)` com lixo → comportamento indefinido/crash; renderização falha silenciosamente.
- **Corrigir:** `unsigned int ID = 0;` no header; em qualquer falha, `glDeleteProgram(ID); ID = 0;`; adicionar `bool isValid() const`; `use()`/setters guardam por `isValid()`; chamadores (`main.cpp`) verificam após construir o `Shader`.

---

## Fase 2 — Alto (estabilidade e silêncio do OpenGL)

### 6. `src/Renderer/Shader.cpp:101` — Sem `glGetError` e uso direto de uniformes `-1`
- **Erro:** não há qualquer chamada a `glGetError` no projeto. Setters passam o resultado bruto de `glGetUniformLocation` para `glUniform*`; quando o uniform não existe, `glGetUniformLocation` devolve `-1` e `glUniform*` gera `GL_INVALID_OPERATION` silencioso.
- **Por que importa:** nome de uniform digitado errado nunca é detetado; renderização sai errada sem aviso. Em `MeshRenderer`, se `transformLoc != -1` mas `viewLoc == -1`, `updateUniforms` chama `glUniformMatrix4fv(-1, ...)` silenciosamente.
- **Corrigir:** wrapper `glCheckError`/`GL_CALL` em builds de debug; rejeitar uniformes `-1` e logar ausentes uma vez na inicialização do material.

### 7. `src/Renderer/Shader.cpp:101` — Sem cache de localidades de uniform
- **Erro:** cada chamada `setBool`/`setInt`/`setFloat`/`setMat4` faz `glGetUniformLocation` → viagem ao driver por uniforme, por frame.
- **Corrigir:** `std::unordered_map<std::string, int> uniformLocationCache` em `Shader`; `glGetUniformLocation` só em falta (preencher em `use()`, o ID do programa não muda depois da construção).

### 8. `include/Engine/Scene.h:143` — Cena inteira reconsultada por frame sem `reserve`
- **Erro:** `push_back` por luz a cada frame sem `reserve`; `getComponent<Light>()` sobre todos os `GameObject`s mesmo estáticos; `MaxSceneLights` (8) nunca imposto.
- **Por que importa:** custo por frame cresce linearmente com objetos estáticos; luzes além de 8 carregadas em vão.
- **Corrigir:** `context.lights.reserve(std::min(gameObjects.size(), MaxSceneLights))`; lista em cache de objetos com luz invalidada só ao adicionar/remover luzes ou alterar transformes; iterar só essa lista e limitar a `MaxSceneLights`.

### 9. `include/OOP/Components/Renderer/MeshRenderer.h:99` — Sem ordenação nem batching por material
- **Erro:** shader e texturas vinculados por objeto → muitas mudanças de estado OpenGL por frame.
- **Corrigir:** em `Scene::render`, agrupar `MeshRenderer`s por material (shader), vincular uma vez por grupo.

### 10. `include/OOP/Components/Camera/Camera.h:30` — Câmera acoplada à `Window` global
- **Erro:** `Camera::getProjectionMatrix` chama `Window::getInstance().getAspectRatio()`.
- **Por que importa:** câmera impossível de testar isoladamente sem janela GLFW; impede múltiplas janelas com aspetos diferentes.
- **Corrigir:** passar `aspectRatio` como argumento (ou injetar interface de viewport).

### 11. `src/Engine/Window.cpp:8` + `src/main.cpp:32` — Singleton `Window` com `new` sem `delete`
- **Erro:** `getInstance` aloca com `new` e nunca faz `delete`; sem `glfwTerminate` determinístico.
- **Por que importa:** vazamento da `Window`; estado global com dono indefinido.
- **Corrigir:** Meyers singleton (`static Window& instance` local) ou `Window::destroy()` antes de `main` retornar, emparelhado com `glfwTerminate()`.

---

## Fase 3 — Médio (robustez, encapsulamento, build)

### 12. `src/main.cpp:107` — Caminhos de assets relativos ao CWD quebram fora da raiz
- **Erro:** shaders/texturas lidos com caminhos relativos; falha só imprime `cerr` e prossegue com estado inválido (`Texture` com `ID = 0`; `bind(0)` vincula textura default sem aviso).
- **Corrigir:** resolver caminhos de assets relativamente ao executável; `Texture::loaded()`/`operator bool()`; `Shader::isValid()`; chamadores verificam e abortam ou avisam claramente.

### 13. `include/OOP/Components/Transform/Transform.h:10-12` + `include/OOP/Components/Light/Light.h:22-30` — Campos públicos quebram encapsulamento
- **Erro:** campos públicos (`position`/`rotation`/`scale`, `type`/`ambient`/`diffuse`/`specular`/`intensity`/`range`); valores inválidos não notificam quem depende deles.
- **Corrigir:** campos privados com setters que validem.

### 14. `include/Engine/Scene.h:134` — Direção da luz acoplada à rotação do `Transform`
- **Erro:** direção da luz direcional derivada de `transform->getForward()`; `Light` não guarda direção própria.
- **Corrigir:** guardar direção na `Light` (ou `LightData`), opcionalmente sincronizada com o `Transform`.

### 15. `include/OOP/Components/InputSystem/InputSystem.h:19` — `InputSystem` singleton acoplado a uma janela
- **Erro:** estado global ligado a uma única `GLFWwindow`.
- **Por que importa:** testes de input requerem janela GLFW real; não há múltiplas janelas com input independente.
- **Corrigir:** injetar a janela (ou interface de input) nos consumidores.

### 16. `include/utils/images/stb_image.h` + `src/Renderer/Texture.cpp:6` — Estado global da stb mutado por textura
- **Erro:** `stbi_set_flip_vertically_on_load(true)` no construtor nunca restaurado; duas texturas com `flipY` diferente dependem da ordem; multithreaded cria corrida de dados.
- **Corrigir:** definir/restaurar o flip à volta de `stbi_load`; documentar thread-safety do estado global da stb. Manter `stb_image.cpp` como única unidade de implementação.

### 17. `include/OOP/Components/Renderer/PhongMaterial.h:121` — Sem validação de caminhos nulos, ID 0 e excesso de luzes
- **Erro:** caminhos nulos → comportamento indefinido; `bind(0)` com ID 0 vincula textura default sem aviso; mais de 8 luzes truncadas silenciosamente.
- **Corrigir:** verificar caminhos nulos nos construtores e falhar rápido; `Texture::loaded()`/`operator bool()`; logar aviso quando `context.lights.size() > MaxSceneLights`.

### 18. `.gitignore:1` — Pasta `build/` versionada (279 ficheiros)
- **Erro:** binários e caches do CMake rastreados apesar de `build/*` no `.gitignore`.
- **Corrigir:** `git rm -r --cached build/` (sem apagar no disco), comitar a remoção, manter ignorado.

### 19. `CMakeLists.txt` — Sem flags de aviso, sanitizers, clang-tidy nem presets
- **Erro:** sem `-Wall -Wextra -Werror`, ASAN/UBSAN, clang-tidy, `CMakePresets.json`.
- **Corrigir:** adicionar flags de aviso e sanitizers em Debug.

### 20. `CMakeLists.txt:54` — Ligação OpenGL redundante no Windows e ausente em macOS
- **Erro:** `if(WIN32) opengl32` além de `OpenGL::GL` (redundante); nenhum tratamento para macOS (framework OpenGL).
- **Corrigir:** remover `opengl32`; adicionar `if(APPLE)` com framework OpenGL.

### 21. `CMakeLists.txt:12` — Dependências descarregadas em tempo de configuração (`FetchContent`)
- **Erro:** build offline impossível; depende de rede e github.com.
- **Corrigir:** vender GLFW/GLM no repositório ou usar `find_package` com `FetchContent` como fallback; documentar pré-requisitos offline.

---

## Fase 4 — Arquitetura e testes

### 22. ECS — `include/OOP/GameObject.h:16` — um componente por tipo, ordem não determinística
- **Erro:** `addComponent` devolve silenciosamente o existente se já houver um; não existe `removeComponent` nem ativação por componente; iteração sobre `unordered_map` não determinística.
- **Corrigir:** vetor de inserção indexado por `type_index` (múltiplos componentes por tipo), `removeComponent`, ativação por componente, iteração estável.

### 23. Ponteiros crues sem dono — `GameObject.h:20`, `Material.h:9`, `Scene.h:63-75`
- **Erro:** `GameObject::scene` e `Material::shader` são ponteiros crues sem dono nem tempo de vida claros; `createGameObject` devolve referência a objeto detido que pode sobreviver ao dono.
- **Corrigir:** dono explícito (`unique_ptr`/`shared_ptr` para donos, referências/`weak_ptr` para observadores); não devolver referências cruas a objetos detidos.

### 24. Acoplamento Scene↔Renderer — `include/Engine/Scene.h:11`
- **Erro:** `RenderContext`, `LightData`, `MaxSceneLights` definidos em `Scene.h`; `MeshRenderer` reconsulta a câmera através de ponteiro cru `scene` armazenado.
- **Corrigir:** mover estruturas de renderização para um cabeçalho do Renderer; `MeshRenderer` consome o `RenderContext` recebido.

### 25. Testes e CI — ausência total
- **Erro:** sem `enable_testing()`, `add_test`, GoogleTest, pasta `tests/`, `.github/` nem CI; README.md tem uma linha.
- **Corrigir:** ativar CTest, adicionar GoogleTest, criar `tests/` com testes unitários de ECS e renderização, ligar ao CI, expandir o README com instruções de build.

---

## Fase 5 — Baixo (otimizações, medir antes de fazer)

### 26. `include/OOP/Components/Transform/Transform.h:14` — Matriz reconstruída por frame
- **Erro:** `getTransformMatrix` reconstrói a matriz por objeto, por frame, mesmo para transformes estáticos.
- **Corrigir:** cache da matriz com bandeira suja, recalcular apenas quando `position`/`rotation`/`scale` mudarem.

### 27. `src/main.cpp:133` — Um `Mesh` separado por cubo (9 malhas idênticas)
- **Erro:** variáveis `mesh`/`lightMesh` nunca usadas; mesmos vértices/índices em buffers GPU separados por objeto.
- **Corrigir:** um único `Mesh` de cubo e um de luz, reutilizados por ponteiro/referência (`MeshRenderer::mesh` passa de `Mesh` por valor para `const Mesh*` não proprietário); remover variáveis não usadas.

---

## Como usar este ficheiro

- Cada item acima é uma alteração a fazer no código-fonte.
- Comece pela **Fase 1** (críticos): sem eles o projeto pode crashar na execução normal.
- Depois de cada alteração, compile e execute para verificar que não regressou nada.
- Este ficheiro foi gerado a partir de auditoria estática: o projeto não foi compilado nem executado (o CMake requer `FetchContent` de rede e não há display GLFW neste ambiente). Valide cada fix em runtime depois de aplicar.

---
*Última atualização: 2026-12-16*