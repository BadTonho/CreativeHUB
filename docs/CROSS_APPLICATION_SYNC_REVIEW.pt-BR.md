# Revisão do Sync entre Aplicativos (2026-12-04)

[English](CROSS_APPLICATION_SYNC_REVIEW.md) · [Português (pt-BR)](CROSS_APPLICATION_SYNC_REVIEW.pt-BR.md) · A versão em inglês prevalece se houver divergência.

**Status:** Registro de análise. Revisado no commit `8b57b14` lendo o código.
Os achados S1–S5, a cobertura ausente nas fronteiras e a documentação
desatualizada foram corrigidos depois (2026-12-04); cada achado termina com sua
resolução. Os riscos menores continuam em aberto. As referências de linha
apontam para `8b57b14` e podem mudar.

Esta revisão cobre como o Hub, o Video Editor, o Image Editor e o Motion Studio
mantêm sincronizados documentos vinculados, saídas publicadas, inicializações e
configurações compartilhadas. Os contratos em si estão descritos em
[Cross-Application Compatibility](CROSS_APPLICATION_COMPATIBILITY.md) e
[backups do Hub](hub/BACKUPS.md).

## Caminhos de sync revisados

| Caminho | Mecanismo |
| --- | --- |
| Video → Image | O Video abre o Image Editor com `--linked-source`, `--linked-document`, `--publish-output`. Ao salvar, o Image Editor grava o `.cimg` e depois publica o PNG de forma atômica (`QSaveFile`). O Video verifica o PNG a cada 500 ms (tamanho + data de modificação) e decodifica as mudanças numa thread de trabalho. |
| Video → Motion | O Video grava um `handoff.json` versão 1 (`libs/motion-handoff`) e abre o Motion Studio com `--motion-handoff-request`. Ao salvar, o Motion exporta para um arquivo temporário e substitui o render publicado de forma atômica. O Video verifica o render a cada 500 ms. |
| Motion → Image | Sidecar `.cimg` por camada. O Motion verifica o PNG publicado a cada 750 ms e o decodifica com `QImageReader`. |
| Hub → editores | O Hub abre um aplicativo, opcionalmente com o caminho de um projeto, e faz backup e relocação de caminhos em documentos `.cimg`, `.csp` e `.motion`. |
| Configurações compartilhadas | Preferência de idioma no namespace INI comum da suíte `CreativeSuite/LanguagePreferences` (`libs/translations`). |

## O que funciona bem

- As publicações são atômicas: `QSaveFile` para os PNGs e documentos do Image,
  e um render temporário que substitui o último válido no Motion.
- Escritas concorrentes são rejeitadas: arquivo de lock mais referência SHA-256
  no Image Editor, e arquivo de lock mais `document_revision` no Motion Studio.
- Resultados assíncronos de atualização são descartados quando o projeto foi
  trocado (`project_generation_`) ou quando o arquivo mudou de novo durante a
  decodificação.
- As versões máximas de backup do Hub (`project_backup_paths.h`: Image 31,
  Video 45, Motion 18) batem com a versão atual gravada por cada editor.

## Achados

### S1. "Abrir projeto" no Hub não abre o projeto

O Hub chama `m_launcher.launch(app, {filePath})`
(`apps/hub/src/ui/main_window.cpp:489`), mas nenhum editor lê um argumento
posicional de projeto:

- o Video Editor lê apenas opções de renderização (`settings/renderer_startup.cpp`);
- o `QCommandLineParser` do Image Editor define apenas as opções `--linked-*`;
- o Motion Studio lê apenas `--motion-handoff-request`.

O aplicativo inicia sem nenhum projeto carregado. Mesmo assim, o Hub registra o
projeto na lista de recentes, porque sua verificação de sucesso só confirma que
o processo iniciou. O `test_app_launcher` verifica a localização do executável,
não se o consumidor abre o arquivo.

**Resolução:** cada editor abre seu argumento posicional na inicialização pelo
caminho de Abrir já existente (veja [Hub project launch](CROSS_APPLICATION_COMPATIBILITY.md#hub-project-launch)).
Coberto por `app-locator-test` e `creative-suite-main-editor-startup-project`;
a abertura nativa pelo Hub continua sendo uma verificação manual.

### S2. Editores instalados não se encontram no Windows

O instalador coloca cada aplicativo em sua própria pasta:
`{localappdata}\Programs\Tonho Studios\{AppName}`
(`packaging/windows/creative-suite-app.iss:32`). O `app_locator`
(`libs/app-locator/src/app_locator.cpp`) procura apenas:

1. um caminho lembrado no QSettings;
2. a pasta do aplicativo que chama, depois `../<id>/{Release,Debug}` e
   `../../<id>/{Release,Debug}`;
3. o `PATH`.

Ele não lê
`HKCU\Software\Tonho Studios\Creative Suite\Installations\<id>\InstallPath`,
que o instalador grava e o Hub já usa. Numa instalação, a primeira edição
vinculada no Image Editor ou no Motion Studio pede ao usuário que localize o
executável. O caminho escolhido fica salvo na identidade QSettings de cada
editor, então o Video Editor e o Motion Studio o lembram separadamente. Nem o
caminho lembrado nem o layout instalado têm cobertura no `app_locator_test`.

**Resolução:** o `app_locator` também procura em `../<nome de exibição>` e no
registro de instalação do Windows, e um executável escolhido fica salvo no
namespace comum da suíte `CreativeSuite/Applications` (veja [Locating another suite application](CROSS_APPLICATION_COMPATIBILITY.md#locating-another-suite-application)).
Coberto por `app-locator-test`; as verificações com editores instalados
continuam manuais.

### S3. Mudanças Image → Motion → Video não se propagam

Quando o Image Editor publica, o Motion Studio atualiza a camada afetada
(`refreshLinkedImagePublications`,
`apps/motion-editor/src/ui/main_window/main_window_image_links.cpp:260`).
`startLinkedPublication()` só é chamado a partir de `saveComposition()`
(`main_window_documents.cpp:354`). A atualização não marca o documento `.motion`
como modificado, então o render vinculado no Video Editor, usado no preview e no
export, continua mostrando a imagem antiga sem nenhum aviso de que está
desatualizado.

**Resolução:** uma publicação de imagem vinculada decodificada republica a
composição salva enquanto ela está vinculada; reabrir pelo handoff também
republica quando uma imagem vinculada é mais nova que o render. Coberto por
`creative-suite-motion-editor-handoff`.

### S4. Uma republicação agrupada pode publicar edições não salvas

Se o usuário salva enquanto um export vinculado está rodando,
`startVideoExport()` retorna cedo e `linked_publication_pending_` continua
ativo. Quando o export termina, `finishExport()` inicia outra publicação
(`apps/motion-editor/src/ui/main_window/main_window_jobs.cpp:264`). Esse export
monta seu snapshot a partir do documento em memória, não da última revisão
salva. Edições feitas depois do segundo save são publicadas, o que quebra a
regra documentada de que alterações não salvas não são transmitidas.

**Resolução:** toda publicação vinculada renderiza `saved_data_`, a última
revisão salva, inclusive **Export Video** numa composição vinculada. Coberto por
`creative-suite-motion-editor-handoff`, que falha sem a correção.

### S5. "Publicação pendente" não é persistida

`linked_publication_pending_` existe só em memória. Se um export vinculado falha
ou é cancelado e o Motion Studio é fechado, nada no `handoff.json` nem no
documento `.motion` registra isso. O Video Editor mantém o render anterior
indefinidamente, e reabrir a composição não tenta publicar de novo.

**Resolução:** o estado pendente é persistido como `<render>.pending`, removido
só depois de uma publicação bem-sucedida; reabrir pelo handoff republica
enquanto ele existir. Coberto por `creative-suite-motion-editor-handoff`.

## Riscos menores

- **A detecção de mudança usa só tamanho + data de modificação.** Em sistemas de
  arquivos com datas pouco precisas (FAT/exFAT 2 s, HFS+ 1 s), dois saves
  rápidos com o mesmo tamanho podem passar despercebidos.
- **O polling roda na thread da interface.** O Video Editor mantém dois timers
  de 500 ms sempre ativos e chama `file_size` e `last_write_time` para cada
  link (`apps/video-editor/src/main_window/main_window_media.cpp:950`). Drives de
  rede podem travar a interface.
- **Tratamento inconsistente de saída ausente.** Quando um PNG vinculado do
  Image some, o Video Editor não registra log nem usa fallback no preview
  (`pollLinkedImageOutputs` o ignora em silêncio). Um render do Motion ausente é
  registrado e informado.
- **Dois decodificadores leem o mesmo PNG publicado.** O Video Editor usa
  `StillImageDecoder`; o Motion Studio usa `QImageReader` com auto-transform.
  Alpha ou orientação EXIF podem diferir entre os consumidores.
- **Custo do fingerprint.** O Image Editor calcula o SHA-256 do `.cimg` inteiro
  duas vezes por save vinculado na thread da interface, o que pesa em
  documentos grandes.
- **Sem instância única.** Cada "Editar" abre um novo processo do Image Editor,
  mesmo com o documento já aberto. A verificação de fingerprint evita perda de
  dados, mas o usuário vê duas janelas no mesmo documento.
- **Organizações de QSettings diferentes.** O Hub usa `CreativeSuite`; os
  editores usam `Creative Suite`. Só a preferência de idioma usa um namespace
  compartilhado explícito.

## Cobertura de regressão nas fronteiras

| Fronteira | Cobertura |
| --- | --- |
| Atualização Image → Video, isolamento de variante de clipe, alpha | Coberta: `main_window_integration_test` |
| Conflito de escrita concorrente no Image Editor | Coberta: `image_editor_ui_test` |
| Atualização Image → Motion e fallback com publicação corrompida | Coberta: `motion_editor_ui_test` |
| Backups do Hub para versões antigas e atuais | Coberta: `hub-backup-format-test` |
| Consumidor do handoff no Motion (`openHandoffRequest`, publicação vinculada) | Coberta desde a correção: `creative-suite-motion-editor-handoff`. O conflito de revisão continua coberto só pela verificação de save no mesmo documento da suíte de UI do Motion. |
| Atualização do render do Motion na janela do Video Editor (`pollLinkedMotionOutputs`, render ausente) | **Parcial:** só no nível do controller (`application_media_services_test`) |
| Hub → editor abrindo projeto | Coberta desde a correção: `app-locator-test` (regra do argumento) e `creative-suite-main-editor-startup-project`; a ligação no Image Editor e no Motion Studio é verificação manual |
| `app_locator` com o layout instalado | Coberta desde a correção: `app-locator-test` |

## Documentação desatualizada

[Cross-Application Compatibility](CROSS_APPLICATION_COMPATIBILITY.md) não
corresponde mais ao código:

- A seção inicial diz que o CSP avança para v31 e o Motion nativo fica na v8; os
  formatos gravados hoje são `.csp` v45 e `.motion` v18.
- Seções diferentes dizem que o Hub aceita "Image v1–30 e rejeita v31" e
  "v1–31, rejeitando v32". `kMaxBackupImageDocumentVersion` é 31.

**Resolução:** o documento agora começa com uma tabela de versões atuais e
explica que as seções de recursos registram as versões vigentes quando cada
recurso foi entregue.

## Trabalho restante

1. Verificações nativas: **Abrir projeto** do Hub em cada editor, abertura de
   um editor pelo outro com os aplicativos instalados, e atualização do Video
   Editor após cada publicação do Motion (veja os índices de regressão do Hub e
   do Motion).
2. Os riscos menores acima, começando pelo tratamento inconsistente de saída
   ausente e pelo polling na thread da interface.
3. Cobertura no nível da janela do Video Editor para `pollLinkedMotionOutputs`.

Cada correção precisa de cobertura de regressão própria, entrada no changelog e
verificação do produtor e do consumidor, conforme o [AGENTS.md](../AGENTS.pt-BR.md)
e a [política de regressão](REGRESSION_POLICY.md).
