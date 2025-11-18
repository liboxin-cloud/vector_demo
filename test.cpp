#include "vector.h"
#include <iostream>
#include <string>
#include <cassert>

// 辅助函数：打印 vector 内容（支持任意可输出的 DataType）
template <typename DataType>
void print_vector(const std::string& name, const my_std::vector<DataType>& vec) {
    std::cout << name << " (size: " << vec.size() << "): ";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << vec[i] << " ";
    }
    std::cout << std::endl;
}

// 测试 1：基础功能（size/isEmpty/push_back/pop_back/clear）
void test_basic_functions() {
    std::cout << "=== 测试 1：基础功能 ===" << std::endl;
    my_std::vector<int> vec;

    // 测试初始状态
    assert(vec.isEmpty() == true);
    assert(vec.size() == 0);
    std::cout << "初始状态：空向量验证通过" << std::endl;

    // 测试 push_back 和扩容
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    vec.push_back(40);
    assert(vec.size() == 4);
    assert(vec.isEmpty() == false);
    print_vector("push_back 4个元素后", vec);  // 预期：10 20 30 40

    // 测试 pop_back
    vec.pop_back();
    assert(vec.size() == 3);
    assert(vec[2] == 30);
    print_vector("pop_back 1次后", vec);  // 预期：10 20 30

    // 测试 clear
    vec.clear();
    assert(vec.size() == 0);
    assert(vec.isEmpty() == true);
    std::cout << "clear 后：空向量验证通过" << std::endl;

    // 测试空向量 pop_back 异常
    try {
        vec.pop_back();
        assert(false);  // 未抛出异常则断言失败
    } catch (const std::runtime_error& e) {
        std::cout << "捕获异常（空向量 pop_back）：" << e.what() << std::endl;
    }

    std::cout << "基础功能测试全部通过！" << std::endl << std::endl;
}

// 测试 2：插入和删除功能（insert/erase）
void test_insert_erase() {
    std::cout << "=== 测试 2：插入和删除功能 ===" << std::endl;
    my_std::vector<int> vec;
    vec.push_back(10);
    vec.push_back(30);
    print_vector("初始向量", vec);  // 预期：10 30

    // 测试 insert：中间插入
    auto it = vec.insert(vec.begin() + 1, 20);
    assert(*it == 20);
    assert(vec.size() == 3);
    print_vector("中间插入 20 后", vec);  // 预期：10 20 30

    // 测试 insert：头插
    vec.insert(vec.begin(), 5);
    assert(vec.size() == 4);
    print_vector("头插 5 后", vec);  // 预期：5 10 20 30

    // 测试 insert：尾插（等价于 push_back）
    vec.insert(vec.end(), 35);
    assert(vec.size() == 5);
    print_vector("尾插 35 后", vec);  // 预期：5 10 20 30 35

    // 测试 erase：删除中间元素
    it = vec.erase(vec.begin() + 2);  // 删除 20
    assert(*it == 30);
    assert(vec.size() == 4);
    print_vector("删除中间元素 20 后", vec);  // 预期：5 10 30 35

    // 测试 erase：删除头元素
    it = vec.erase(vec.begin());  // 删除 5
    assert(*it == 10);
    assert(vec.size() == 3);
    print_vector("删除头元素 5 后", vec);  // 预期：10 30 35

    // 测试 erase：删除尾元素
    it = vec.erase(vec.end() - 1);  // 删除 35
    assert(it == vec.end());
    assert(vec.size() == 2);
    print_vector("删除尾元素 35 后", vec);  // 预期：10 30

    // 测试无效迭代器 insert 异常
    try {
        vec.insert(nullptr, 40);  // 空指针
        assert(false);
    } catch (const std::runtime_error& e) {
        std::cout << "捕获异常（无效 insert 迭代器）：" << e.what() << std::endl;
    }

    // 测试无效迭代器 erase 异常
    try {
        vec.erase(vec.end());  // end() 不可删
        assert(false);
    } catch (const std::runtime_error& e) {
        std::cout << "捕获异常（无效 erase 迭代器）：" << e.what() << std::endl;
    }

    std::cout << "插入删除功能测试全部通过！" << std::endl << std::endl;
}

// 测试 3：拷贝构造和赋值运算符
void test_copy_assign() {
    std::cout << "=== 测试 3：拷贝构造和赋值运算符 ===" << std::endl;
    my_std::vector<int> vec1;
    vec1.push_back(1);
    vec1.push_back(2);
    vec1.push_back(3);
    print_vector("原向量 vec1", vec1);  // 预期：1 2 3

    // 测试拷贝构造
    my_std::vector<int> vec2(vec1);
    assert(vec2 == vec1);
    assert(vec2.size() == vec1.size());
    print_vector("拷贝构造 vec2", vec2);  // 预期：1 2 3

    // 测试赋值运算符
    my_std::vector<int> vec3;
    vec3 = vec1;
    assert(vec3 == vec1);
    print_vector("赋值构造 vec3", vec3);  // 预期：1 2 3

    // 测试自我赋值（无崩溃）
    vec1 = vec1;
    assert(vec1.size() == 3);
    std::cout << "自我赋值验证通过" << std::endl;

    // 测试修改拷贝后的向量，不影响原向量
    vec2[1] = 200;
    assert(vec2[1] == 200);
    assert(vec1[1] == 2);  // 原向量未被修改
    print_vector("修改 vec2 后", vec2);  // 预期：1 200 3
    print_vector("原 vec1 未变", vec1);  // 预期：1 2 3

    std::cout << "拷贝构造和赋值测试全部通过！" << std::endl << std::endl;
}

// 测试 4：查找和索引访问（find/operator[]）
void test_find_index() {
    std::cout << "=== 测试 4：查找和索引访问 ===" << std::endl;
    my_std::vector<std::string> str_vec;
    str_vec.push_back("apple");
    str_vec.push_back("banana");
    str_vec.push_back("cherry");
    print_vector("字符串向量", str_vec);  // 预期：apple banana cherry

    // 测试 operator[] 读取和修改
    assert(str_vec[0] == "apple");
    str_vec[1] = "orange";
    assert(str_vec[1] == "orange");
    print_vector("修改索引1后", str_vec);  // 预期：apple orange cherry

    // 测试 find 找到元素
    auto find_it = str_vec.find("orange");
    assert(find_it != str_vec.end());
    assert(*find_it == "orange");
    std::cout << "find 找到元素：" << *find_it << std::endl;

    // 测试 find 未找到元素
    find_it = str_vec.find("grape");
    assert(find_it == str_vec.end());  // 改为判断是否等于 end()
    std::cout << "find 未找到元素：grape（验证通过）" << std::endl;

    // 测试索引越界异常
    try {
        str_vec[10];  // 超出 size=3
        assert(false);
    } catch (const std::out_of_range& e) {
        std::cout << "捕获异常（索引越界）：" << e.what() << std::endl;
    }

    std::cout << "查找和索引访问测试全部通过！" << std::endl << std::endl;
}

// 测试 5：迭代器遍历
void test_iterator() {
    std::cout << "=== 测试 5：迭代器遍历 ===" << std::endl;
    my_std::vector<int> vec;
    for (int i = 0; i < 5; ++i) {
        vec.push_back(i * 10);  // 0, 10, 20, 30, 40
    }

    // 迭代器遍历读取
    std::cout << "迭代器遍历：";
    int expected = 0;
    for (my_std::vector<int>::iterator it = vec.begin(); it != vec.end(); ++it) {
        assert(*it == expected);
        std::cout << *it << " ";
        expected += 10;
    }
    std::cout << std::endl;

    // 迭代器遍历修改
    for (my_std::vector<int>::iterator it = vec.begin(); it != vec.end(); ++it) {
        *it *= 2;  // 0, 20, 40, 60, 80
    }
    print_vector("迭代器修改后", vec);  // 预期：0 20 40 60 80

    std::cout << "迭代器测试全部通过！" << std::endl << std::endl;
}

// 主函数：执行所有测试
int main() {
    std::cout << "==================== my_std::vector 功能测试 ====================" << std::endl << std::endl;

    test_basic_functions();
    test_insert_erase();
    test_copy_assign();
    test_find_index();
    test_iterator();

    std::cout << "==================== 所有测试全部通过！ ====================" << std::endl;
    return 0;
}
