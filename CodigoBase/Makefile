# ==========================================================
# Makefile - FotoXop
# =========================================================

# 1️⃣ Variáveis (para facilitar manutenção)
CFLAGS=-O0 -std=c11 -Wall -Werror -Wextra -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow -g -fno-omit-frame-pointer -fsanitize=address,undefined -fno-sanitize-recover=undefined
CLIBS=-lm
LDFLAGS = -fsanitize=address,undefined # Flags usadas no linking (geram o executável)
PKG = `pkg-config --cflags --libs gtk+-3.0`
EXECUTAVEL=FotoXop.exe # nome do executável final
HEADERS=$(wildcard *.h) # qualquer alteração em um .h (ex.: ETAPA em Util.h) recompila o projeto

# ==========================================================
# 2️⃣ Alvo principal (primeiro alvo → padrão ao rodar "make")
# ==========================================================

all: $(EXECUTAVEL)

$(EXECUTAVEL): main.o Cor.o Filtros.o Imagem.o AVL.o Lista.o Pilha.o UI.o Testes.o Util.o
	@echo "🔧 Ligando objetos e gerando executável..."
	@cc main.o Cor.o Filtros.o Imagem.o AVL.o Lista.o Pilha.o UI.o Testes.o Util.o $(CLIBS) $(LDFLAGS) $(PKG) -o $(EXECUTAVEL)
	@echo "✅ Compilação concluída."
	@echo "🚀 Para executar o programa digite ./$(EXECUTAVEL) no terminal."

# ==========================================================
# 3️⃣ Regras para gerar os arquivos objeto
#===========================================================

main.o: main.c $(HEADERS)
	@echo "🧩 Compilando main.c"
	@cc $(CFLAGS) $(PKG) -c main.c

Filtros.o: Filtros.c $(HEADERS)
	@echo "🧩 Compilando Filtros.c"
	@cc $(CFLAGS) $(PKG) -c Filtros.c

Imagem.o: Imagem.c $(HEADERS)
	@echo "🧩 Compilando Imagem.c"
	@cc $(CFLAGS) $(PKG) -c Imagem.c

AVL.o: AVL.c $(HEADERS)
	@echo "🧩 Compilando AVL.c"
	@cc $(CFLAGS) $(PKG) -c AVL.c

Lista.o: Lista.c $(HEADERS)
	@echo "🧩 Compilando Lista.c"
	@cc $(CFLAGS) $(PKG) -c Lista.c

Pilha.o: Pilha.c $(HEADERS)
	@echo "🧩 Compilando Pilha.c"
	@cc $(CFLAGS) $(PKG) -c Pilha.c

UI.o: UI.c $(HEADERS)
	@echo "🧩 Compilando UI.c"
	@cc $(CFLAGS) $(PKG) -c UI.c

Cor.o: Cor.c $(HEADERS)
	@echo "🧩 Compilando Cor.c"
	@cc $(CFLAGS) -c Cor.c

Testes.o: Testes.c $(HEADERS)
	@echo "🧩 Compilando Testes.c"
	@cc $(CFLAGS) $(PKG) -c Testes.c

Util.o: Util.c $(HEADERS)
	@echo "🧩 Compilando Util.c"
	@cc $(CFLAGS) -c Util.c

# ==========================================================
# 4️⃣ Alvos auxiliares (não geram arquivos → PHONY)
# ==========================================================

.PHONY: clean run

# Limpa os arquivos temporários
clean:
	@echo "🧹 Limpando arquivos compilados..."
	@rm -rf *.o $(EXECUTAVEL)
	@echo "🧼 Diretório limpo!"

# Executa o programa (compila antes se necessário)
run: $(EXECUTAVEL)
	@echo "🚀 Executando o programa"
	@ASAN_OPTIONS=detect_leaks=1 LSAN_OPTIONS=suppressions=gtk.supp:print_suppressions=0 ./$(EXECUTAVEL)
# 	@LSAN_OPTIONS=suppressions=gtk.supp ./$(EXECUTAVEL)
