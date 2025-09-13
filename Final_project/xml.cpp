#include"xml.h"

int main() {
    // 示例数据
    int  my_int = 42;
    double my_double = 3.14;
    std::string my_string = "Hello, World!";
    std::pair<int, double> my_pair = {1, 2.5};
    std::map<int, std::string> my_map = {{1, "abc"}, {2, "bcs"}};
    std::set<std::string> my_set = {"aa", "bb", "cc", "dd", "we"};
    std::vector<std::pair<int, double>> my_vec = {{1, 2.5}, {3, 4.7}};
    std::list<std::string> my_list = {"hello", "world"};
    MyStruct my_struct = {10, 20.5, "test", {{1, "one"}, {2, "two"}}};

    // 序列化
    Serialization_xml::serialize_to_xml(my_int, "int_data.xml");
    Serialization_xml::serialize_to_xml(my_double, "double_data.xml");
    Serialization_xml::serialize_to_xml(my_string, "string_data.xml");
    Serialization_xml::serialize_to_xml(my_pair, "pair_data.xml");
    Serialization_xml::serialize_to_xml(my_map, "map_data.xml");
    Serialization_xml::serialize_to_xml(my_set, "set_data.xml");
    Serialization_xml::serialize_to_xml(my_vec, "vec_data.xml");
    Serialization_xml::serialize_to_xml(my_list, "list_data.xml");
    Serialization_xml::serialize_to_xml(my_struct, "struct_data.xml");

    // 反序列化
    int deserialized_int;
    double deserialized_double;
    std::string deserialized_string;
    std::pair<int, double> deserialized_pair;
    std::map<int, std::string> deserialized_map;
    std::set<std::string> deserialized_set;
    std::vector<std::pair<int, double>> deserialized_vec;
    std::list<std::string> deserialized_list;
    MyStruct deserialized_struct;

    Serialization_xml::deserialize_from_xml(deserialized_int, "int_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_double, "double_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_string, "string_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_pair, "pair_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_map, "map_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_set, "set_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_vec, "vec_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_list, "list_data.xml");
    Serialization_xml::deserialize_from_xml(deserialized_struct, "struct_data.xml");

    // 输出
    std::cout << "Deserialized int: " << deserialized_int << std::endl;
    std::cout << "Deserialized double: " << deserialized_double << std::endl;
    std::cout << "Deserialized string: " << deserialized_string << std::endl;
    std::cout << "Deserialized pair: " << deserialized_pair.first << ", " << deserialized_pair.second << std::endl;
    std::cout << "Deserialized map:" << std::endl;
    for (const auto& pair : deserialized_map) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }
    std::cout << "\nDeserialized set:" << std::endl;
    for (const auto& item : deserialized_set) {
        std::cout << item << std::endl;
    }
    std::cout << "\nDeserialized vector:" << std::endl;
    for (const auto& p : deserialized_vec) {
        std::cout << p.first << ", " << p.second << std::endl;
    }
    std::cout << "\nDeserialized list:" << std::endl;
    for (const auto& s : deserialized_list) {
        std::cout << s << std::endl;
    }
    std::cout << "\nDeserialized struct:" << std::endl;
    std::cout << "a: " << deserialized_struct.a << ", b: " << deserialized_struct.b
              << ", c: " << deserialized_struct.c << std::endl;
              std::cout << "d:" << std::endl;
              for (const auto& pair : deserialized_struct.d) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }

    return 0;
}