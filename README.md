# yt-dl

Ferramenta de linha de comando em C para baixar vídeos e áudios do YouTube por ID, salvando direto no diretório `HOME`.

Funciona em Linux/Unix com `gcc`, `yt-dlp` e `ffmpeg`.

## Instalação

Compile o código-fonte:

```bash
gcc yt_dlp.c -o yt-dl

```

## Recursos

* Fila de múltiplos IDs com contador de progresso
* Extração de áudio (`MP3`, `WAV`) e download ou conversão de vídeo (`MP4`, `WEBM`)
* Atualização da dependência externa via flag
* Salvamento automático na pasta `HOME`

## Uso

Baixar áudio em MP3:

```bash
./yt-dl --mp3 dQw4w9WgXcQ

```

Baixar vários vídeos convertidos para MP4 ou ver a ajuda:

```bash
./yt-dl --mp4-conv ID1 ID2 ID3
./yt-dl --help

```

### Opções

* `--mp3` — Extrai áudio em MP3
* `--wav` — Extrai áudio em WAV
* `--mp4` — Baixa vídeo em MP4
* `--webm` — Baixa vídeo em WEBM
* `--mp4-conv` — Baixa e converte vídeo para MP4
* `--webm-conv` — Baixa e converte vídeo para WEBM
* `-u, --update` — Atualiza o backend de download
* `-v, --version` — Exibe versões do programa e do backend
* `-h, --help` — Exibe ajuda e sai
