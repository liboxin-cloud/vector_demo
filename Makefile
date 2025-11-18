# 编译器和编译选项
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra  # C++11标准，开启常用警告
TARGET = vector_test  # 可执行文件名称
SRCS = test.cpp       # 源文件（你的测试代码文件）
HDRS = vector.h       # 头文件（确保依赖检测生效）

# 默认目标：编译生成可执行文件
all: $(TARGET)

# 链接目标文件生成可执行文件
$(TARGET): $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

# 运行可执行文件
run: $(TARGET)
	./$(TARGET)

# 清理生成的文件
clean:
	rm -f $(TARGET)  # 删除可执行文件
	rm -f *.o        # 清理可能生成的目标文件（若后续拆分源文件可保留）

# 伪目标声明（避免与同名文件冲突）
.PHONY: all run clean
