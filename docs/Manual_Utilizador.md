# Manual de Utilizador - Immersive Gallery

## 1. Objetivo da aplicação

Immersive Gallery é uma galeria interativa desenvolvida em openFrameworks. A aplicação apresenta imagens como quadros dentro de um espaço visual, usa metadados para organizar os elementos e permite interação através de rato, teclado e webcam.

## 2. Preparação

Antes de executar:

1. Instalar Visual Studio Community com suporte C++.
2. Instalar openFrameworks para Windows / Visual Studio.
3. Copiar a pasta `InteractiveGallery` para `openFrameworks/apps/myApps/`.
4. Abrir o Project Generator do openFrameworks.
5. Importar ou atualizar o projeto.
6. Confirmar os addons:
   - `ofxGui`
   - `ofxOpenCv`
   - `ofxXmlSettings`
7. Abrir o `.sln` gerado no Visual Studio.
8. Executar em `x64 Debug`.

Os ficheiros de imagem, XML e Haar Cascade devem estar em:

```text
InteractiveGallery/bin/data
```


## 3. Controlos

| Ação | Controlo |
|---|---|
| Ver metadados de uma imagem | Passar o rato sobre a imagem |
| Selecionar imagem | Mover o rato sobre a imagem |
| Abrir imagem em ecrã completo | Clicar na imagem |
| Entrar/sair de ecrã completo | Tecla `f` |
| Próxima imagem | Seta direita |
| Imagem anterior | Seta esquerda |
| Zoom in/out | Scroll do rato |
| Pausar/retomar som ambiente | Barra de espaço |
| Reorganizar imagens | Fazer movimento forte perante a webcam |
| Navegação por swipe | Fazer movimento horizontal perante a webcam |

## 4. Metadados visuais

Quando o rato se aproxima de uma imagem, aparecem três valores:

- `L`: luminância média.
- `E`: densidade de arestas.
- `V`: variância da luminância.

Estes valores não são apenas informativos. Eles controlam a aparência, o movimento e a semelhança entre imagens:

- A luminância influencia a escala/profundidade.
- A densidade de arestas influencia o tamanho do quadro.
- A variância influencia a oscilação vertical.
- A combinação dos três valores define a distância entre imagens.

## 5. Interação por webcam

A webcam é usada para detetar movimento e presença.

Movimento corporal forte reorganiza a galeria, movendo as imagens para novas posições alvo. Movimento muito forte aumenta o zoom. Movimento horizontal pode ser interpretado como um swipe para mudar a imagem ativa.

A deteção de face aparece como um retângulo verde sobre a imagem da webcam. Isto serve como feedback visual de presença e demonstra a integração de visão por computador na instalação.

## 6. Adicionar novas imagens

Para adicionar novas imagens manualmente:

1. Copiar o ficheiro `.jpg` para `InteractiveGallery/bin/data`.
2. Abrir `metadata.xml`.
3. Criar uma nova entrada:

```xml
<media>
    <file>nova_imagem.jpg</file>
    <x>100</x>
    <y>100</y>
    <meanLuminance>120</meanLuminance>
    <variance>800</variance>
    <edgeDensity>5000</edgeDensity>
</media>
```

4. Guardar o XML e voltar a executar a aplicação.

