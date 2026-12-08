#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

// Nome e versão do programa
//==========================
#define NOME_PROG "baixa_midia"
#define VER_PROG "1.0"

// Configurações e ferramenta externa
//===================================
#define FERRAMENTA "yt-dlp"
#define TAM_BUF 1024

// Exibe o menu de ajuda
//======================
void help(void) {
	printf("%s: Download de videos e musicas com %s\n", NOME_PROG, FERRAMENTA);
	printf("---------------------------------------------------------\n");
	printf("Uso: %s [Formato] [ID do video] ...\n\n", NOME_PROG);

	printf("Comandos:\n");
	printf("---------\n");
	printf("  -h, --help\t\tMostra esta ajuda\n");
	printf("  -u, --update\t\tAtualiza o %s\n", FERRAMENTA);
	printf("  -v, --version\t\tMostra a versao\n\n");

	printf("Formatos:\n");
	printf("---------\n");
	printf("  --mp3\t\t\tExtrai audio e converte para MP3\n");
	printf("  --wav\t\t\tExtrai audio e converte para WAV\n");
	printf("  --mp4\t\t\tBaixa video em MP4\n");
	printf("  --webm\t\tBaixa video em WEBM\n");
	printf("  --mp4-conv\t\tBaixa e converte video para MP4\n");
	printf("  --webm-conv\t\tBaixa e converte video para WEBM\n");
}

// Exibe a versao do programa e do yt-dlp
//=======================================
void versao(void) {
	printf("%s v%s\n", NOME_PROG, VER_PROG);
	printf("Ferramenta (%s):\n", FERRAMENTA);
	system(FERRAMENTA " --version");
}

// Exibe cabecalho e diretorio de destino
//=======================================
void cabecalho(void) {
	char dir_atual[TAM_BUF];

	if (getcwd(dir_atual, sizeof(dir_atual)) == NULL) {
		snprintf(dir_atual, sizeof(dir_atual), "desconhecido");
	}

	printf("================================================\n");
	printf("%s v%s                 [Ctrl+C] Cancelar\n", NOME_PROG, VER_PROG);
	printf("================================================\n");
	printf("Requer %s e ffmpeg instalados no sistema.\n", FERRAMENTA);
	printf("Destino: %s\n\n", dir_atual);
}

// Executa o comando montado no shell
//===================================
void rodar_cmd(const char *fmt, const char *id_vid) {
	char cmd[TAM_BUF];

	snprintf(cmd, sizeof(cmd), fmt, id_vid);
	system(cmd);
}

// Processa um ID de video de acordo com o formato
//================================================
void baixar_item(const char *fmt_arg, const char *id_vid) {
	if (strcmp(fmt_arg, "--mp3") == 0) {
		rodar_cmd(FERRAMENTA " -x --audio-format mp3 \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else if (strcmp(fmt_arg, "--wav") == 0) {
		rodar_cmd(FERRAMENTA " -x --audio-format wav \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else if (strcmp(fmt_arg, "--mp4") == 0) {
		rodar_cmd(FERRAMENTA " -f mp4 \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else if (strcmp(fmt_arg, "--webm") == 0) {
		rodar_cmd(FERRAMENTA " -f webm \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else if (strcmp(fmt_arg, "--mp4-conv") == 0) {
		rodar_cmd(FERRAMENTA " --recode-video mp4 \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else if (strcmp(fmt_arg, "--webm-conv") == 0) {
		rodar_cmd(FERRAMENTA " --recode-video webm \"https://www.youtube.com/watch?v=%s\"", id_vid);
	} else {
		printf("Erro: formato invalido '%s'. Use --help.\n", fmt_arg);
	}
}

// Trata o encerramento pelo teclado
//==================================
void sair(int sinal) {
	printf("\n\nDownload cancelado pelo usuario.\n");
	printf("Obrigado por usar o %s v%s!\n", NOME_PROG, VER_PROG);
	(void)sinal;
	exit(0);
}

// Fluxo principal
//================
int main(int argc, char *argv[]) {
	signal(SIGINT, sair);
	char *home;
	int i;
	int total;

	home = getenv("HOME");
	if (home != NULL) {
		chdir(home);
	}

	if (argc < 2) {
		printf("Erro: faltam argumentos. Use --help.\n");
		return 1;
	}

	if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
		ajuda();
		return 0;
	}

	if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0) {
		versao();
		return 0;
	}

	if (strcmp(argv[1], "-u") == 0 || strcmp(argv[1], "--update") == 0) {
		printf("Atualizando %s...\n", FERRAMENTA);
		system(FERRAMENTA " -U");
		return 0;
	}

	if (argc < 3) {
		printf("Erro: informe pelo menos um ID de video. Use --help.\n");
		return 1;
	}

	cabecalho();
	total = argc - 2;

	for (i = 2; i < argc; i++) {
		printf("[%d/%d] Processando ID: %s\n", i - 1, total, argv[i]);
		baixar_item(argv[1], argv[i]);
	}

// Encerra o programa sem erros
//=============================
	return 0;
}
