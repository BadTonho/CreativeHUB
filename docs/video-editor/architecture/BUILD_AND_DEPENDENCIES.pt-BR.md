# Build e dependências

[English](BUILD_AND_DEPENDENCIES.md) · A versão em inglês prevalece em caso de divergência.

## Catálogo de funções

A pintura dos cartões/ícones de Functions fica isolada em `function_palette_item_delegate`.
A aplicação e o alvo de regressão de atalhos compilam esse auxiliar de Qt Widgets/Gui.
Os ícones são primitivas vetoriais originais pintadas com QPainter/QIconEngine;
não há assets de ícones externos, plugins SVG nem novas dependências.

O alvo de regressão independente do gerenciador de atalhos/Functions agora compila
o catálogo de efeitos existente e linka a biblioteca de diagnóstico existente.
Functions não adiciona pacote nem dependência de renderização. Compile o Video
Editor em Debug e os testes afetados de atalhos, aplicação, controlador de Edit,
Effects e Fusion/Timeline; nenhum executável do Hub ou de outra aplicação é
necessário.


## Catálogo de efeitos por workspace

O alvo de regressão independente do timeline-widget agora compila o catálogo de
efeitos existente e linka a biblioteca de diagnóstico existente, para que a
validação de soltar (drop) use os mesmos metadados de workspace do dock. Isso não
adiciona dependência externa. A mudança no catálogo é local ao Video Editor;
compile seu executável Debug e os testes afetados de UI, grafo, histórico e
projeto. O Hub e as outras aplicações não são afetados.


## Gerador de fundo

A integração do gerador de fundo não adiciona dependência de terceiros. O alvo de regressão do painel de efeitos linka a biblioteca de diagnóstico existente para falhas acionáveis nas configurações de favoritos. Compile o Video Editor, o Hub e seus testes afetados; executáveis de aplicações não relacionadas não são necessários.

Status: **provisório**.

Os alvos de regressão de reprodução de vídeo e de métricas de desempenho do
preview linkam o Qt Gui para os tipos de imagem de composição do observador de
desempenho do preview existente. Compilá-los do zero faz parte do gate de
regressão local; um executável compilado anteriormente não consegue verificar
essas dependências. A decodificação compartilhada em si mantém sua API
independente de Qt; as fixtures de teste YUV com tags usam as bibliotecas FFmpeg
existentes.

O `version-string` do `vcpkg.json` na raiz é apenas informativo; as versões das
aplicações são definidas uma única vez em `packaging/app-versions.json`, e o
manifesto permanece na linha de base 0.1.0 até uma preparação de release
autorizada por um mantenedor. A biblioteca `creative-suite::app-locator` (somente
Qt Core) contém a busca compartilhada dos executáveis irmãos da suíte usada pelo
Hub e pelos dois editores.

O `vcpkg.json` na raiz rastreia o Qt 6 por meio de `qtbase` e `qtmultimedia`, e o
FFmpeg por meio de `ffmpeg`, com `nvcodec`, `amf` e `qsv` condicionais no Windows
x64 e `nvcodec`, `vaapi` e `qsv` no Linux x86/x64, nos dois manifestos. Eles
adicionam dependências de integração de hardware de código aberto com versão
fixada, sem o toolkit CUDA nem o driver do fabricante. As opções LGPL do FFmpeg
permanecem inalteradas; a aceitação em tempo de execução é separada. Veja
[o contrato do pipeline](../gpu/GPU_PIPELINE.md).
O Image Editor também usa o complemento `qtimageformats` para que seus plugins de
E/S de imagem WebP e TIFF possam ser implantados. O Video Editor usa os
componentes `AVFORMAT`, `AVCODEC`, `AVUTIL`, `SWSCALE` e `SWRESAMPLE` do FFmpeg.
O Qt Multimedia é opcional na configuração local do CMake, para que um ambiente
de desenvolvimento sem o módulo ainda compile o fallback de relógio de vídeo; uma
instalação completa via vcpkg fornece `Qt6::Multimedia` e habilita o `QAudioSink`.
O Motion Studio também linka o Qt OpenGLWidgets da dependência qtbase existente
para sua [prévia direta por textura](../../motion-editor/gpu/GPU_TEXTURE_PREVIEW.md)
experimental, sob as mesmas obrigações de licença do Qt; não adiciona novo pacote
externo.
O Image Editor agora também linka OpenGL/OpenGLWidgets para seu compositor raster
compartilhado e a apresentação direta no canvas, sob as mesmas obrigações de
licença do Qt. A integração nativa de vídeo/D3D em
`creative-suite::composition-opengl` é opcional com BUILD_VIDEO_MEDIA_LIBRARY; uma
configuração somente do Image Editor compila a composição raster sem o FFmpeg.
Builds unificados com integração de vídeo podem manter suas importações do FFmpeg
em Debug; a aplicação e os testes raster implantam o runtime de mídia existente
pelo auxiliar compartilhado. Builds somente do Image Editor não invocam esse
auxiliar. Veja o
[limite raster do Image Editor](../../image-editor/gpu/GPU_ACCELERATION_PLAN.md).
O CMake descobre essas dependências pelo toolchain selecionado ou por um
`CMAKE_PREFIX_PATH` fornecido externamente; os arquivos-fonte não devem conter um
caminho absoluto de máquina de desenvolvedor.

A linha de base atual do Qt no vcpkg habilita por padrão o driver SQL do
PostgreSQL, que compila o `libpq` e exige o Autoconf no macOS. O port `gperf`
fixado também exige Autoconf, Autoconf Archive, Automake e Libtool no Linux e no
macOS. O GitHub Actions instala essas ferramentas de build do host com `apt` no
Linux e, quando o job do macOS está habilitado, com o Homebrew no macOS; o Linux
também instala o NASM para o FFmpeg, o `libdrm-dev` para o build do `libva` do
vcpkg e o `libltdl-dev` para o build do `libxcrypt` do vcpkg. Quem contribui em
um Ubuntu local também precisa de `bison` e `flex` para o port `libpq` do vcpkg
(habilitado pelo driver SQL do Qt) e da família `libxcb*-dev` (o workflow de CI
instala `'^libxcb.*-dev'`) junto com `libx11-xcb-dev` para a feature XCB do
`qtbase` no vcpkg; sem eles, a configuração falha no `libpq` ou no `qtbase`,
respectivamente. Se a seleção de features do vcpkg ou as dependências dos ports
mudarem, revise esses pré-requisitos com um build limpo nas duas plataformas.

A matriz de CI atualmente roda apenas Windows e Ubuntu 24.04. O Ubuntu 26.04 (a
versão que alguns colaboradores usam) não está coberto: o port `libsystemd`
v257.8 do vcpkg falha ao compilar nele com `-Werror=override-init`, portanto a
validação em Linux 26.04 está **pendente**. A reprodução em uma máquina Ubuntu
26.04.1 real refinou o diagnóstico original: a mesma falha ocorre com o GCC 13.4,
então não é específica do toolchain GCC 15. Os headers atuais do sistema definem
`EFSBADCRC` como alias de `EBADMSG` e `EFSCORRUPTED` como alias de `EUCLEAN`; o
`src/basic/errno-to-name.h` gerado inicializa os dois índices, o que dispara o
diagnóstico de inicializador designado duplicado. Um overlay local do vcpkg que
estende o `generate-errno-list.sh` para filtrar esses dois aliases (como os
aliases parisc existentes) permitiu compilar o port `libsystemd`, mas o build
completo das quatro aplicações a partir desse overlay **ainda não foi validado**.
Trate isso como uma solução provisória, não como uma configuração de build
suportada.
A correção upstream é conhecida: o PR
[#40806](https://github.com/systemd/systemd/pull/40806) do systemd adicionou
esses dois aliases ao filtro do `generate-errno-list.sh` e entrou no systemd
260.0. No vcpkg, o PR [#51570](https://github.com/microsoft/vcpkg/pull/51570)
removeu a flag `-Werror=override-init` do `libsystemd` 257.8#2, e o port atual é
o 260.2#1; a issue [#52642](https://github.com/microsoft/vcpkg/issues/52642) do
vcpkg acompanha os relatos com linhas de base antigas e recomenda atualizar a
linha de base. Mover a linha de base fixada deste repositório para uma versão
corrigida do `libsystemd` é, portanto, a provável solução durável, mas essa
decisão cabe aos mantenedores e não é tomada aqui.

O job do macOS está pausado porque não há um ambiente macOS disponível para
reproduzir suas falhas (o build do `qtbase` no vcpkg falha em `__yield`). A
validação de build e testes no macOS está, portanto, **pendente**, e o macOS não
é declarado validado para release. Reabilite o job adicionando `macos-latest` às
duas listas de plataformas na expressão da matriz em `.github/workflows/ci.yml`;
o passo do Homebrew é mantido para essa finalidade.

### Executando o workflow de CI

O `Build and test` roda somente sob demanda, para limitar o uso do GitHub
Actions. Inicie-o pela aba Actions do repositório (**Run workflow**) ou com
`gh workflow run ci.yml --ref <branch> -f platforms=all|windows|linux`. Escolher
uma plataforma compila apenas essa entrada da matriz. Uma nova execução para o
mesmo ref e a mesma escolha de plataforma cancela a que ainda estiver em
andamento. Como nada roda automaticamente, dispare-o antes de fazer merge e antes
de criar a tag de um release; o processo de release exige uma execução
bem-sucedida para o commit marcado.

O workflow restaura os pacotes vcpkg pré-compilados (Qt, FFmpeg e as demais
dependências) do cache do Actions, com chave baseada no `vcpkg.json`, na linha de
base do vcpkg e nos arquivos de triplet, e os salva após a configuração mesmo que
o build do projeto falhe depois. Ele compila as dependências com os triplets
somente Release em `cmake/vcpkg-triplets/` (`x64-windows-release`,
`x64-linux-release`), que correspondem aos triplets padrão, exceto por não
compilarem as bibliotecas Debug. Esses triplets são exclusivos do CI: builds
locais e o `release.yml` mantêm os triplets padrão, portanto o CI valida um
conjunto de dependências Release equivalente, mas não idêntico byte a byte, ao do
build de release. A primeira execução após uma mudança no manifesto recompila as
dependências e é lenta; as execuções seguintes reutilizam o cache.

As duas plataformas geram as fixtures de vídeo de referência com a ferramenta de
linha de comando do FFmpeg antes dos testes; o job do Windows a instala com o
Chocolatey quando a imagem do runner não a tem. Ambas excluem os testes com o
rótulo `native-gpu`, porque os runners hospedados não têm GPU. Rode-os
localmente em hardware real com
`ctest --test-dir build -C Release -L native-gpu`; uma execução bem-sucedida do
CI não os cobre.

## Linhas de base de versão do Qt e das plataformas

O manifesto vcpkg da raiz resolve o Qt pela linha de base do registro
configurado; não há um pin separado do pacote Qt 6.12.0. O Qt 6.12 foi proposto
anteriormente como linha de base alvo para preservar o suporte ao Windows 10, mas
essa proposta não foi validada como a versão mínima da suíte. Verifique novamente
o suporte atual de plataformas do Qt e os pacotes vcpkg selecionados antes de
mudar a linha de base ou declarar suporte em releases.

Linux e macOS continuam sendo alvos obrigatórios do produto. As linhas de base de
distribuição e versão de SO, as arquiteturas e a validação de release deles
permanecem em aberto até que o projeto tenha ambientes de build e teste
adequados.

No Windows, o build do CMake invoca a ferramenta de implantação do Qt descoberta
a partir do alvo Qt importado, para que o executável na árvore de build receba as
DLLs do Qt e o plugin de plataforma necessários. A instalação via CMake também
gera um diretório de implantação autocontido para as plataformas desktop
suportadas.

O Qt e o FFmpeg são usados atualmente sob seus termos de licenciamento de código
aberto.
O alvo opcional `creative-suite::composition-opengl` usa os módulos Gui/OpenGL do
Qt existentes e as APIs públicas do OpenGL 3.2 Core, sem adicionar pacote ou
licença de terceiros. O `creative-suite::composition` continua utilizável sem o
Qt. Os testes de composição nativa implantam o mesmo runtime do Qt e reportam
contextos indisponíveis como ignorados; um skip em ambiente sem tela não é
aceitação de driver. O Video Editor é o primeiro consumidor; o Motion Studio
também tem composição/efeitos GPU compartilhados em caráter experimental.

A biblioteca interna `creative-suite::effects` fornece filtros visuais RGBA em
CPU ao Video Editor e depende apenas do tipo de quadro compartilhado e da
biblioteca padrão do C++. Não adiciona pacote, codec, módulo do Qt nem licença. O
Video Editor é seu primeiro consumidor; a integração por outras aplicações é
trabalho futuro. Veja [o contrato de efeitos](EFFECTS.md).

Antes de distribuir binários, o projeto deve registrar os módulos, codecs,
licenças, arquivos de implantação e obrigações de código-fonte/relinkagem exatos
exigidos pela configuração escolhida.

As capacidades de mídia atuais do Release de desenvolvimento no Windows e as
notas de licenciamento do runtime estão registradas no
[Inventário de capacidades de mídia do Release no Windows](../validation/MEDIA_CAPABILITIES_WINDOWS_RELEASE.md).
Esse retrato não é um manifesto de distribuição; repita-o contra o pacote real de
cada plataforma alvo antes do release.

Quando `BUILD_IMAGE_EDITOR` está habilitado, o teste da janela principal do Video
Editor linka o núcleo do Image Editor para gerar uma fixture produtora de PNG
mascarado real. A aplicação Video Editor em si não ganha dependência do Image
Editor. A fixture é omitida em builds somente do Video Editor, enquanto as
verificações de PNG vinculado existentes permanecem.
O teste nativo `creative-suite-main-editor-gpu-timeline` também linka essa fixture
produtora para comparar o consumo e a atualização de PNG mascarado pelo backend
GPU real do worker. Isso não adiciona dependência do Image Editor ao executável
do Video Editor.

O alvo de regressão de reprodução de áudio linka as bibliotecas video-encoding e
video-media existentes para gerar fixtures AAC dentro do processo. Não precisa de
executável externo de linha de comando do FFmpeg nem de nova dependência; as
verificações de conteúdo de amostras comparam o seek com a decodificação
sequencial em taxas de entrada/saída iguais e diferentes.

A expansão de hardware fixada solicita `nvcodec`, `amf` e `qsv` no Windows x64, e
`nvcodec`, `vaapi` e `qsv` no Linux x86/x64. O port da linha de base habilita o
VideoToolbox no macOS sem feature adicional. As dependências são ffnvcodec
12.2.72.0 (MIT), headers AMD AMF 1.4.36 (MIT), mfx-dispatch 1.35.1
(BSD-3-Clause) e libva 2.20.0 no Linux (MIT). Os drivers dos fabricantes
continuam externos; nenhum driver proprietário nem toolkit CUDA é incluído. Essas
features mantêm o build LGPL compartilhado do FFmpeg e exigem os avisos e as
obrigações de código-fonte na distribuição. A descoberta no registro não
estabelece aceitação em tempo de execução. Repita o teste explícito de
codificador de hardware em cada dispositivo e SO alvo.

## Composição Vulkan opcional

`ENABLE_VULKAN_RENDERER` habilita a descoberta opcional dos arquivos de
desenvolvimento do Vulkan e do glslang em tempo de build. A feature opcional
`vulkan` do vcpkg fornece headers, loader e ferramentas de shader do host. O CI
solicita essa feature nas três plataformas.
Os shaders são compilados em headers gerados na árvore de build; nenhum
compilador de shader é necessário em tempo de execução. O loader é carregado
dinamicamente, de modo que a inicialização com OpenGL/CPU continua possível sem
Vulkan. Veja [dependências e avisos](../gpu/VULKAN_RENDERER.md).

## Protótipo opcional Vulkan / NVENC

`BUILD_VULKAN_NVENC_PROTOTYPE=ON` adiciona apenas o executável experimental em
`build/prototypes/vulkan-nvenc/Release/`; o padrão é OFF. Ele reutiliza
`creative-suite::composition-opengl`, o codificador de vídeo FFmpeg/pool de
quadros nativos existente e o Qt Gui, sem dependência da UI dos editores nem SDK
de codificação adicional.
O código de memória externa/keyed mutex do Windows é compilado somente quando
existem Vulkan e interoperabilidade nativa de vídeo. Builds sem suporte mantêm
stubs explícitos de indisponibilidade.
A fábrica Vulkan comum não habilita implicitamente extensões de exportação
nativa.

Isso não adiciona pacote de terceiros nem obrigação de licença além dos já
rastreados Qt, FFmpeg, Vulkan-Headers/glslang e APIs de sistema do Windows. Nenhum
compilador de shader é distribuído. As flags e regras de liberação do pool do
codificador nativo existente não mudam.
Compile o Video Editor canônico separadamente para verificar a compatibilidade
compartilhada; nunca copie o executável de pesquisa para um diretório de saída de
aplicação. Veja
[comandos de build/execução e propriedade](../../../prototypes/vulkan-nvenc/README.md).

O Video Editor agora reutiliza a ponte para trabalhos Vulkan/NVENC qualificados,
independentemente de BUILD_VULKAN_NVENC_PROTOTYPE. A inicialização solicita a
interoperabilidade de forma oportunista; builds sem suporte no Windows e builds
fora do Windows mantêm RGBA. Essa integração não adiciona pacote, SDK de codec,
compilador de shader em tempo de execução nem obrigação de licença. Recompile a
composição/mídia compartilhada e os consumidores afetados do Video/Motion/Image,
incluindo a configuração de composição com Vulkan/mídia desabilitados, após mudar
esses contratos. Veja
[seleção e propriedade de recursos](../gpu/VULKAN_NATIVE_EXPORT.md).

O diagnóstico CREATIVE_SUITE_NVENC_NATIVE_LATENCY do codificador compartilhado
iguala delay e lookahead apenas para comparações controladas; as configurações
RGBA normais são preservadas.
Uma retirada entre APIs não confirmada mantém seus recursos/reserva limitados até
o fim do processo, em vez de liberar ou reutilizar memória com consumidores
desconhecidos.
Sua regressão em processo separado verifica que o app registra o código de erro e
preserva o destino anterior. Nenhuma nova dependência é introduzida.

O protótipo opcional Vulkan/NVENC existente também compila o experimento de
entrada decodificada. O WindowsNv12Converter privado compartilhado é usado tanto
pelo OpenGL quanto pela ponte explícita de entrada Vulkan. Seu HLSL continua
usando a API de sistema D3DCompile do Windows já linkada; a operação 10 do Vulkan
é compilada nas variantes SPIR-V existentes em tempo de build. Nenhum pacote, SDK
de codificação ou dependência privada do Qt é adicionado. A nova entrada do CTest
é creative-suite-vulkan-decoded-pipeline. Skips em máquinas sem suporte não são
aceitação nativa. Veja
[o contrato do protótipo](../gpu/VULKAN_DECODE_PROTOTYPE.md).

## Intermediários reduzidos no protótipo nativo

O experimento independente de entrada decodificada usa kernels de fronteira
SPIR-V privados gerados em tempo de build: BGRA amostrado -> RGBA8_UINT quando
suportado (o blit legado é mantido) e RGBA8_UINT -> RGBA8_UNORM sem um scratch
inteiro. Os pipelines são lazy e os detalhes de plataforma permanecem privados.
Efeitos ordenados e a alocação do canvas liberam wrappers desnecessários,
enquanto as barreiras de comando e os leases de conclusão existentes protegem o
uso pela GPU. O decodificador continua separado do orçamento de sessão conhecido
de 256 MiB. Não há mudança na seleção de entrada da aplicação, em dependências,
formatos ou versões. Veja o [contrato](../gpu/VULKAN_DECODE_PROTOTYPE.md) e a
[evidência em 4K](../performance/VULKAN_DECODE_4K_WINDOWS_2026-10-17.md).

O auxiliar de testes isolados aceita um TIMEOUT inteiro positivo opcional (o
padrão de 120 s não muda). A matriz de codecs 4K define 300 s tanto para o seu
wrapper de processo filho quanto para o CTest, para que o wrapper não imponha
silenciosamente um tempo menor. A configuração deve rejeitar valores zero ou não
inteiros, e os comandos gerados devem manter 120 s para testes comuns e 300 s
para essa matriz.

## Processamento de áudio

O Video Editor exige explicitamente o AVFILTER do FFmpeg, além dos componentes de
codec/formato/reamostragem existentes. O alvo estático
`creative-suite-video-audio-filters`, pertencente à aplicação, encapsula
highpass, deesser, afftdn, bandreject e adeclick; ele linka as bibliotecas FFmpeg
e de diagnóstico existentes. Nenhum novo pacote de terceiros, download de modelo
ou subprocesso executável é introduzido. O libavfilter local reporta LGPL
2.1-or-later; os avisos e as obrigações de distribuição do FFmpeg existentes se
aplicam. Preview/exportação e as regressões diretas de mix/reprodução de áudio
linkam esse alvo e implantam o runtime FFmpeg existente.
Compile o Video Editor, o Hub e os testes afetados; executáveis de outras
aplicações estão fora dessa mudança de formato/consumidor.

## Modelo de voz RNNoise incluído

`creative-suite-video-voice-isolation` linka o Qt Core e o alvo
FFmpeg/diagnóstico existente; nenhum novo pacote de runtime de terceiros é
introduzido. Seu recurso Qt embute o modelo padrão fixo RNNoise v0.1 no formato
de texto arnndn.
O SHA-256 do modelo, a revisão de conversão upstream e os avisos BSD-3-Clause
estão registrados ao lado do asset. Extraia de forma lazy e atômica; verifique
antes de usar.
Os avisos do modelo e da licença acompanham as saídas de build/instalação. As
obrigações LGPL do FFmpeg existentes permanecem. Veja
[isolamento de voz](../features/VOICE_ISOLATION.md).
