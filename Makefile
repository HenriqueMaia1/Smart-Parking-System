# Para compilar e rodar os testes: Digite make test. Ele vai compilar e rodar
# os arquivos

# Para compilar o projeto principal: Digite make(ou make all)
# Para limpar tudo só digitar make clean

CC = g++
CFLAGS = -std=c++11 -Wall -Iinclude -MMD -MP --coverage

#Variaveis de diretórios
TEST = tests
SRC = src
INCLUDE = include
BUILD = build

#Pega todos os arquivos .cpp do src e coloca numa string gigante
SRCS = $(wildcard $(SRC)/*.cpp)
#Todos os arquivos .cpp em SRCS substitua o caminho para BUILS e coloque .o no final
OBJS = $(patsubst $(SRC)/%.cpp, $(BUILD)/%.o, $(SRCS))

#Pega todos os arquivos .cpp do tests
TEST_SRCS = $(wildcard $(TEST)/*.cpp)
TEST_OBJS = $(patsubst $(TEST)/%.cpp, $(BUILD)/%.o, $(TEST_SRCS))
#Cria uma lista de arquivos .d, só troca de .o para .d
DEPS = $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

TARGET = $(BUILD)/estacionamento
TEST_TARGET = $(BUILD)/testes

#Cria uma lista de objetos sem o main para criar o executavel de testes
OBJS_WITHOUT_MAIN = $(filter-out $(BUILD)/main.o, $(OBJS))

#Para fazer o executavel
all: $(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TARGET): $(OBJS)
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@


#Compila o executavel de testes
$(TEST_TARGET): $(TEST_OBJS) $(OBJS_WITHOUT_MAIN)
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@

#Regra genérica para fazer todos os .o da pasta srcs
$(BUILD)/%.o: $(SRC)/%.cpp
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

#Regra generica para fazer todos os .o da pasta tests
$(BUILD)/%.o: $(TEST)/%.cpp
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

#Regra para limpar
clean:
	rm -rf $(BUILD)/*.o $(BUILD)/*.d $(BUILD)/*.gcno $(BUILD)/*.gcda $(TARGET) $(TEST_TARGET)

#Inclui as dependencias
-include $(DEPS)