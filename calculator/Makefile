# Имя компилятора
CXX = g++

# Флаги компиляции
CXXFLAGS = -std=c++17 -Wall

# Имя исполняемого файла
TARGET = calculator

# Исходные файлы
SOURCES = main.cpp

# Сборка основной программы
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) -lm

# Цель для очистки собранных файлов
clean:
	rm -f $(TARGET) *.o

# Цель-псевдоним для сборки
all: $(TARGET)

# Указываем, что цели 'all' и 'clean' не являются файлами
.PHONY: all clean
