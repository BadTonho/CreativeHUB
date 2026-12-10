# Painel Direito da Aba Color (Keyframes Dock)

[English](COLOR_KEYFRAMES_DOCK.md) · A versão em inglês prevalece em caso de divergência.

Status: **Estágio 2 (funcional) implementado para todas as três páginas do painel direito (`colorKeyframesDock`): 1 (Keyframes), 2 (Scopes) e 3 (Info).**

## Resumo das Páginas

| Botão | Página | Status e Funcionalidades |
| --- | --- | --- |
| 1 | Keyframes | Sincronização real do playhead e *scrubbing* com a timeline, duração e FPS do clipe selecionado, marcadores de keyframes de Power Windows do `color::Graph`, filtro de trilhas (`All`/`Corrector`/`Sizing`), zoom horizontal (1× a 8×), trava (*Lock*), modo compacto (*Collapse*) e ativação/desativação de nós (*Enable*) com Undo/Redo. |
| 2 | Scopes | Gráficos ao vivo de **Waveform**, **Parade**, **Histogram** e **Vectorscope** reutilizando o pipeline assíncrono existente em `ColorWorkspace` (`renderScopeFrame` / `calculateScope`), alternância de graticule (*Settings*) e janela flutuante redimensionável (*Expand*). |
| 3 | Info | Preenchimento automático dos metadados reais do clipe selecionado (`File Name`, `Reel Name`, `Start T/C`, `End T/C`, `Duration`, `Frames`, `Version`, `Frame Rate`, `Source Res`, `Codec`) e estado do workspace (`Clips`, `Ref Mode`, `Wipe Style`). |

## Verificação

- Cobertura automatizada em `apps/video-editor/tests/ui/color_workspace_test.cpp` validando metadados em `InfoPage`, entrega/limpeza de frames em `ScopesPage`, sincronização de playhead, *scrubbing*, trava (*Lock*) e alternância de nós em `KeyframesPage`.
