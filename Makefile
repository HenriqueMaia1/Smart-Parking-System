CC = g++
CFLAGS = -std=c++11 -Wall -Iinclude -MMD -MP

#Variaveis de diretórios
SRC = src
INCLUDE = include
BUILD = build

#Pega todos os arquivos .cpp do src e coloca numa string gigante
SRCS = $(wildcard $(SRC)/*.cpp)
#Todos os arquivos .cpp em SRCS substitua o caminho para BUILS e coloque .o no final
OBJS = $(patsubst $(SRC)/%.cpp, $(BUILD)/%.o, $(SRCS))

#Cria uma lista de arquivos .d, só troca de .o para .d
DEPS = $(OBJS:.o=.d)

TARGET = $(BUILD)/estacionamento

#Para fazer o executavel
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@


#Regra genérica para fazer todos os .o
$(BUILD)/%.o: $(SRC)/%.cpp
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@


#Regra para limpar
clean:
	rm -rf $(BUILD)/*.o $(BUILD)/*.d $(TARGET)

#Inclui as dependencias
-include $(DEPS)