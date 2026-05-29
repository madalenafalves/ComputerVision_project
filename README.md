# ComputerVision_project

Projeto openFrameworks para a cadeira de Multimédia / Computer Vision.

## Como correr em Windows


1. Instalar Visual Studio Community com o workload **Desktop development with C++**.
2. Fazer download do openFrameworks para **Windows / Visual Studio** em https://openframeworks.cc/download/.
3. Extrair o openFrameworks, por exemplo para:

   ```text
   C:\openFrameworks\of_v0.12.1_vs_release
   ```

4. Copiar a pasta `InteractiveGallery` para dentro de:

   ```text
   C:\openFrameworks\of_v0.12.1_vs_release\apps\myApps\InteractiveGallery
   ```

5. Abrir o Project Generator do openFrameworks, importar/atualizar o projeto `InteractiveGallery`, e confirmar os addons:

   ```text
   ofxGui
   ofxOpenCv
   ofxXmlSettings
   ```

   Se for necessário seguir exatamente o enunciado com `ofxCv`, instalar também esse addon em `openFrameworks\addons\ofxCv` e adicioná-lo no Project Generator.

6. Abrir o ficheiro `.sln` gerado no Visual Studio.
7. Escolher `x64` + `Debug` e carregar em **Local Windows Debugger**.


## Documentação

- Relatório final: `docs/Relatorio_Final.md`
- Manual de utilizador: `docs/Manual_Utilizador.md`
