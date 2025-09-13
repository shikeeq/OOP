#include "BinarySerialization.h"

void test_binary_serialization() {
    // 测试整数类型
    int n0 = 256, n1;
    std::ofstream ofs_int("int.data", std::ios::binary);
    BinarySerialization::serialize(n0, ofs_int);
    ofs_int.close();
    std::ifstream ifs_int("int.data", std::ios::binary);
    BinarySerialization::deserialize(n1, ifs_int);
    ifs_int.close();
    std::cout << "n0 == n1: " << (n0 == n1 ? "True" : "False") << std::endl;

    // 测试浮点数类型
    double d0 = 3.14, d1;
    std::ofstream ofs_double("double.data", std::ios::binary);
    BinarySerialization::serialize(d0, ofs_double);
    ofs_double.close();
    std::ifstream ifs_double("double.data", std::ios::binary);
    BinarySerialization::deserialize(d1, ifs_double);
    ifs_double.close();
    std::cout << "d0 == d1: " << (d0 == d1 ? "True" : "False") << std::endl;

    // 测试字符类型
    char c0 = 'A', c1;
    std::ofstream ofs_char("char.data", std::ios::binary);
    BinarySerialization::serialize(c0, ofs_char);
    ofs_char.close();
    std::ifstream ifs_char("char.data", std::ios::binary);
    BinarySerialization::deserialize(c1, ifs_char);
    ifs_char.close();
    std::cout << "c0 == c1: " << (c0 == c1 ? "True" : "False") << std::endl;

    // 测试布尔类型
    bool b0 = true, b1;
    std::ofstream ofs_bool("bool.data", std::ios::binary);
    BinarySerialization::serialize(b0, ofs_bool);
    ofs_bool.close();
    std::ifstream ifs_bool("bool.data", std::ios::binary);
    BinarySerialization::deserialize(b1, ifs_bool);
    ifs_bool.close();
    std::cout << "b0 == b1: " << (b0 == b1 ? "True" : "False") << std::endl;

    // 测试字符串类型
    std::string s0 = "Hello, World!", s1;
    std::ofstream ofs_string("string.data", std::ios::binary);
    BinarySerialization::serialize(s0, ofs_string);
    ofs_string.close();
    std::ifstream ifs_string("string.data", std::ios::binary);
    BinarySerialization::deserialize(s1, ifs_string);
    ifs_string.close();
    std::cout << "s0 == s1: " << (s0 == s1 ? "True" : "False") << std::endl;

    // 测试 std::set 类型
    std::set<int> set0 = {1, 2, 3, 4, 5}, set1;
    std::ofstream ofs_set("set.data", std::ios::binary);
    BinarySerialization::serialize(set0, ofs_set);
    ofs_set.close();
    std::ifstream ifs_set("set.data", std::ios::binary);
    BinarySerialization::deserialize(set1, ifs_set);
    ifs_set.close();
    std::cout << "set0 == set1: " << (set0 == set1 ? "True" : "False") << std::endl;

    // 测试 std::list 类型
    std::list<double> list0 = {1.1, 2.2, 3.3}, list1;
    std::ofstream ofs_list("list.data", std::ios::binary);
    BinarySerialization::serialize(list0, ofs_list);
    ofs_list.close();
    std::ifstream ifs_list("list.data", std::ios::binary);
    BinarySerialization::deserialize(list1, ifs_list);
    ifs_list.close();
    std::cout << "list0 == list1: " << (list0 == list1 ? "True" : "False") << std::endl;

    // 测试 std::vector 类型
    std::vector<std::string> vec0 = {"one", "two", "three"}, vec1;
    std::ofstream ofs_vec("vec.data", std::ios::binary);
    BinarySerialization::serialize(vec0, ofs_vec);
    ofs_vec.close();
    std::ifstream ifs_vec("vec.data", std::ios::binary);
    BinarySerialization::deserialize(vec1, ifs_vec);
    ifs_vec.close();
    std::cout << "vec0 == vec1: " << (vec0 == vec1 ? "True" : "False") << std::endl;

    // 测试 std::map 类型
    std::map<std::string, int> map0 = {{"one", 1}, {"two", 2}, {"three", 3}}, map1;
    std::ofstream ofs_map("map.data", std::ios::binary);
    BinarySerialization::serialize(map0, ofs_map);
    ofs_map.close();
    std::ifstream ifs_map("map.data", std::ios::binary);
    BinarySerialization::deserialize(map1, ifs_map);
    ifs_map.close();
    std::cout << "map0 == map1: " << (map0 == map1 ? "True" : "False") << std::endl;

    // 测试 std::pair 类型
    std::pair<int, double> pair0 = {2, 3.1}, pair1;
    std::ofstream ofs_pair("pair.data", std::ios::binary);
    BinarySerialization::serialize(pair0, ofs_pair);
    ofs_pair.close();
    std::ifstream ifs_pair("pair.data", std::ios::binary);
    BinarySerialization::deserialize(pair1, ifs_pair);
    ifs_pair.close();
    std::cout << "pair0 == pair1: " << (pair0 == pair1 ? "True" : "False") << std::endl;

    struct UserDefinedType {
        int idx;
        std::string name;
        std::list<double> data;
    };
    UserDefinedType obj0 = {1, "Example", {1.1, 2.2, 3.3}}, obj1;
    std::ofstream ofs_obj("user_defined.data", std::ios::binary);
    BinarySerialization::serialize(obj0.idx,ofs_obj);
    BinarySerialization::serialize(obj0.name, ofs_obj);
    BinarySerialization::serialize(obj0.data, ofs_obj);
    ofs_obj.close();
    std::ifstream ifs_obj("user_defined.data", std::ios::binary);
    BinarySerialization::deserialize(obj1.idx, ifs_obj);
    BinarySerialization::deserialize(obj1.name, ifs_obj);
    BinarySerialization::deserialize(obj1.data, ifs_obj);
    ifs_obj.close();
    std::cout << "UserDefinedType obj0 == obj1: " << (obj0.idx == obj1.idx && obj0.name == obj1.name && obj0.data == obj1.data ? "True" : "False") << std::endl;
}
void test_smart_pointer_serialization() {
    std::unique_ptr<int> uptr = std::make_unique<int>(123);
    std::ofstream ofs("uptr_int.bin", std::ios::binary);
    BinarySerialization::serialize(uptr, ofs);
    ofs.close();
    std::unique_ptr<int> uptr2;
    std::ifstream ifs("uptr_int.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr2, ifs);
    ifs.close();
    std::cout << "uptr_int == uptr2_int: " << (uptr && uptr2 && *uptr == *uptr2 ? "True" : "False") << std::endl;

    std::unique_ptr<double> uptr_double = std::make_unique<double>(3.14);
    std::ofstream ofs_double("uptr_double.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_double, ofs_double);
    ofs_double.close();
    std::unique_ptr<double> uptr_double2;
    std::ifstream ifs_double("uptr_double.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_double2, ifs_double);
    ifs_double.close();
    std::cout << "uptr_double == uptr2_double: " << (uptr_double && uptr_double2 && *uptr_double == *uptr_double2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::string> uptr_str = std::make_unique<std::string>("Hello, Smart Pointer!");
    std::ofstream ofs_str("uptr_str.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_str, ofs_str);
    ofs_str.close();
    std::unique_ptr<std::string> uptr_str2;
    std::ifstream ifs_str("uptr_str.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_str2, ifs_str);
    ifs_str.close();
    std::cout << "uptr_str == uptr2_str: " << (uptr_str && uptr_str2 && *uptr_str == *uptr_str2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::vector<std::string>> uptr_vec = std::make_unique<std::vector<std::string>>(std::vector<std::string>{"one", "two", "three"});
    std::ofstream ofs_vec("uptr_vec.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_vec, ofs_vec);
    ofs_vec.close();
    std::unique_ptr<std::vector<std::string>> uptr_vec2;
    std::ifstream ifs_vec("uptr_vec.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_vec2, ifs_vec);
    ifs_vec.close();
    std::cout << "uptr_vec == uptr2_vec: " << (uptr_vec && uptr_vec2 && *uptr_vec == *uptr_vec2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::list<double>> uptr_list = std::make_unique<std::list<double>>(std::list<double>{1.1, 2.2, 3.3});
    std::ofstream ofs_list("uptr_list.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_list, ofs_list);
    ofs_list.close();
    std::unique_ptr<std::list<double>> uptr_list2;
    std::ifstream ifs_list("uptr_list.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_list2, ifs_list);
    ifs_list.close();
    std::cout << "uptr_list == uptr2_list: " << (uptr_list && uptr_list2 && *uptr_list == *uptr_list2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::set<int>> uptr_set = std::make_unique<std::set<int>>(std::set<int>{1, 2, 3, 4, 5});
    std::ofstream ofs_set("uptr_set.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_set, ofs_set);
    ofs_set.close();
    std::unique_ptr<std::set<int>> uptr_set2;
    std::ifstream ifs_set("uptr_set.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_set2, ifs_set);
    ifs_set.close();
    std::cout << "uptr_set == uptr2_set: " << (uptr_set && uptr_set2 && *uptr_set == *uptr_set2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::map<std::string, int>> uptr_map = std::make_unique<std::map<std::string, int>>(std::map<std::string, int>{{"one", 1}, {"two", 2}});
    std::ofstream ofs_map("uptr_map.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_map, ofs_map);
    ofs_map.close();
    std::unique_ptr<std::map<std::string, int>> uptr_map2;
    std::ifstream ifs_map("uptr_map.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_map2, ifs_map);
    ifs_map.close();
    std::cout << "uptr_map == uptr2_map: " << (uptr_map && uptr_map2 && *uptr_map == *uptr_map2 ? "True" : "False") << std::endl;

    std::unique_ptr<std::pair<int, double>> uptr_pair = std::make_unique<std::pair<int, double>>(std::make_pair(2, 3.1));
    std::ofstream ofs_pair("uptr_pair.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_pair, ofs_pair);
    ofs_pair.close();
    std::unique_ptr<std::pair<int, double>> uptr_pair2;
    std::ifstream ifs_pair("uptr_pair.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_pair2, ifs_pair);
    ifs_pair.close();
    std::cout << "uptr_pair == uptr2_pair: " << (uptr_pair && uptr_pair2 && *uptr_pair == *uptr_pair2 ? "True" : "False") << std::endl;
  
    struct UserDefinedType {
        int idx;
        std::string name;
        std::vector<double> data;
    };
    std::unique_ptr<UserDefinedType> uptr_obj = std::make_unique<UserDefinedType>(UserDefinedType{1, "Example", {1.1, 2.2, 3.3}});
    std::ofstream ofs_obj("uptr_user_defined.bin", std::ios::binary);
    BinarySerialization::serialize(uptr_obj->idx, ofs_obj);
    BinarySerialization::serialize(uptr_obj->name, ofs_obj);
    BinarySerialization::serialize(uptr_obj->data, ofs_obj);
    ofs_obj.close();
    std::unique_ptr<UserDefinedType> uptr_obj2 = std::make_unique<UserDefinedType>();
    std::ifstream ifs_obj("uptr_user_defined.bin", std::ios::binary);
    BinarySerialization::deserialize(uptr_obj2->idx, ifs_obj);
    BinarySerialization::deserialize(uptr_obj2->name, ifs_obj);
    BinarySerialization::deserialize(uptr_obj2->data, ifs_obj);
    ifs_obj.close();
    std::cout << "UserDefinedType uptr_obj == uptr2_obj: " << (uptr_obj && uptr_obj2 && uptr_obj->idx == uptr_obj2->idx && uptr_obj->name == uptr_obj2->name && uptr_obj->data == uptr_obj2->data ? "True" : "False") << std::endl;
}

int main() {
    test_binary_serialization();
    std::cout<< "-----------------------------------------" << std::endl;
    std::cout<< "Smart Pointer Serialization Test" << std::endl;
    test_smart_pointer_serialization();
    return 0;
}
