# Painel Inferior da Aba Color (Motion Effects Dock)

[English](COLOR_PANELS_DOCK.md) · A versão em inglês prevalece em caso de divergência.

Status: **Estágio 2 (funcional) implementado para todas as seis páginas do painel esquerdo (`colorMotionEffectsDock`): 1 (Camera Raw), 2 (Color Match), 3 (Primaries - Color Bars), 4 (High Dynamic Range - Color Wheels), 5 (RGB Mixer) e 6 (Motion Effects).**

## Resumo das Páginas e Motores

| Botão | Página | Função | Motor atual |
| --- | --- | --- | --- |
| 1 | Camera Raw | Desenvolvimento e pré-grade (exposição, temperatura Kelvin, sombras/altas luzes, nitidez, perfil log e monocromático) | `video.camera_raw` (CPU) |
| 2 | Color Match | Amostragem do frame atual e ajuste para temperatura, gama e nível de branco alvo | Gera/atualiza `video.primary_grade` |
| 3 | Primaries - Color Bars | Lift, Gamma, Gain, Offset, Contrast, Pivot, Temp, Tint, Sat e Auto Balance | `video.primary_grade` (CPU, OpenGL, Vulkan) |
| 4 | High Dynamic Range - Color Wheels | 4 rodas por zona tonal (`Dark`, `Shadow`, `Light`, `Global`) + controles globais | `video.hdr_wheels` (CPU) |
| 5 | RGB Mixer | Matriz 3×3 de mistura de canais, atalhos de troca (`R↔G`, `G↔B`, `B↔R`), `Monochrome` e `Preserve Luminance` | `video.rgb_mixer` (CPU) |
| 6 | Motion Effects | Redução de ruído espacial bilateral (YCbCr), fallback adaptativo para Temporal NR e Motion Blur | `video.motion_effects` (CPU) |

## Conversão de Escalas em Primaries - Color Bars

A página `Primaries - Color Bars` converte as escalas da interface para os parâmetros existentes de `video.primary_grade`:

- **Lift** (`[-1, 1]` + mestre `Y`) → `[-100, 100]` (`* 100`)
- **Gamma** (`[-1, 1]` + mestre `Y`) → `[25, 400]` (`>= 0: 100 + v * 300`, `< 0: 100 + v * 75`)
- **Gain** (`[0, 4]` × mestre `Y`) → `[0, 200]` (`clamp(c * y * 100, 0, 200)`)
- **Offset** (`[0, 50]`, padrão `25`) → `[-100, 100]` (`(v - 25) * 4`)
- **Contrast** (`[0, 2]`) → `[0, 200]` (`* 100`), **Pivot** (`[0, 1]`) → `[0, 100]` (`* 100`)
- **Temp** (`[-4000, 4000]`) → `[-100, 100]` (`/ 40`), **Tint** (`[-100, 100]`) → `1:1`
- **Sat** (`[0, 100]`) → `[0, 200]` (`* 2`)

## Limitações Conhecidas e Próximos Passos

- **Camera Raw**: atua como processador de desenvolvimento sobre qualquer clipe; decodificação nativa de formatos RAW proprietários (`.R3D`, `.BRAW`, CinemaDNG) depende de decisão futura de SDK/licença.
- **Color Match**: amostra automaticamente uma grade 4×6 centralizada do frame atual; alinhamento manual de 4 cantos sobre o Viewer fica para uma etapa futura.
- **Motion Effects**: Spatial NR e Motion Blur rodam por frame; Temporal NR multi-frame real (look-ahead de frames vizinhos) exige extensão no pipeline de playback e exportação.

## Verificação

- Cobertura automatizada em `apps/video-editor/tests/ui/color_workspace_test.cpp` validando passthrough de identidade, processamento de pixels em `libs/effects` e sincronização entre as 6 páginas e `color::Graph`.
