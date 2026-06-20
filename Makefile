CC = gcc
CFLAGS = -Wextra -Werror -Iheaders

TARGET = calculator

# 1. Kaynak dosyaları, sizin ürettiğiniz isme göre netleştiriyoruz
SRCS = main.c \
       src/vector.c \
       src/token.c \
       src/ast.c \
       src/parser.tab.c \
       src/lex.flex_.c # lex.yy.c yerine tam olarak sizin isminiz yazıldı

# 2. Tüm nesne (.o) dosyalarını obj/ klasörü altında toplayacak şekilde ayarlıyoruz
OBJS = $(patsubst %.c, obj/%.o, $(notdir $(SRCS)))

all: obj $(TARGET)

# obj klasörü yoksa otomatik oluşturur
obj:
	mkdir -p obj

# Matematik kütüphanesini (-lm) en sona ekleyerek pow() hatasını çözüyoruz
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET) -lm

# ------------------------------------------
# Flex ve Bison Otomasyon Kuralları
# ------------------------------------------
src/parser.tab.c headers/parser.tab.h: parser.y
	bison -d parser.y -o src/parser.tab.c
	mv src/parser.tab.h headers/

# Sizin istediğiniz lex.flex_.c çıktısını tam adıyla üretiyoruz
src/lex.flex_.c: lexer.l headers/parser.tab.h
	flex -Pflex_ -o src/lex.flex_.c lexer.l

# ------------------------------------------
# Nesne Dosyalarını obj/ Klasörüne Üretme Kuralları
# ------------------------------------------
# Ana klasördeki .c dosyaları için (Örn: main.c -> obj/main.o)
obj/%.o : %.c headers/parser.tab.h
	$(CC) $(CFLAGS) -c $< -o $@

# src/ klasöründeki .c dosyaları için (Örn: src/lex.flex_.c -> obj/lex.flex_.o)
obj/%.o : src/%.c headers/parser.tab.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf obj $(TARGET) src/parser.tab.c src/lex.flex_.c headers/parser.tab.h

