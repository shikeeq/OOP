#ifndef BINARY_SERIALIZATION_H
#define BINARY_SERIALIZATION_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <memory>
#include <utility>
#include <sstream>
#include <map>
#include <set>
#include <list>

namespace BinarySerialization {

    // 序列化基本类型（支持整数、浮点数等）
    template <typename T>
    void serialize(const T& obj, std::ofstream& ofs) {
        ofs.write(reinterpret_cast<const char*>(&obj), sizeof(T));
    }

    // 反序列化基本类型
    template <typename T>
    void deserialize(T& obj, std::ifstream& ifs) {
        ifs.read(reinterpret_cast<char*>(&obj), sizeof(T));
    }

    // 序列化 std::string
    void serialize(const std::string& str, std::ofstream& ofs) {
        size_t size = str.size();
        ofs.write(reinterpret_cast<const char*>(&size), sizeof(size));  // 先写入字符串的长度
        ofs.write(str.c_str(), size);  // 再写入字符串的内容
    }

    // 反序列化 std::string
    void deserialize(std::string& str, std::ifstream& ifs) {
        size_t size;
        ifs.read(reinterpret_cast<char*>(&size), sizeof(size));  // 读取字符串长度
        char* buffer = new char[size + 1];  // 分配内存
        ifs.read(buffer, size);  // 读取字符串内容
        buffer[size] = '\0';  // 确保字符串结束符
        str = buffer;  // 转换为 std::string
        delete[] buffer;  // 释放内存
    }

    // 序列化 std::vector
    template <typename T>
    void serialize(const std::vector<T>& vec, std::ofstream& ofs) {
        size_t size = vec.size();
        ofs.write(reinterpret_cast<const char*>(&size), sizeof(size));  // 先写入容器大小
        for (const auto& element : vec) {
            serialize(element, ofs);  // 递归序列化容器中的每个元素
        }
    }

    // 反序列化 std::vector
    template <typename T>
    void deserialize(std::vector<T>& vec, std::ifstream& ifs) {
        size_t size;
        ifs.read(reinterpret_cast<char*>(&size), sizeof(size));  // 读取容器大小
        vec.resize(size);
        for (auto& element : vec) {
            deserialize(element, ifs);  // 递归反序列化容器中的每个元素
        }
    }

    // 序列化 std::map
    template <typename K, typename V>
    void serialize(const std::map<K, V>& map, std::ofstream& ofs) {
        size_t size = map.size();
        ofs.write(reinterpret_cast<const char*>(&size), sizeof(size));  // 写入容器大小
        for (const auto& pair : map) {
            serialize(pair.first, ofs);  // 序列化键
            serialize(pair.second, ofs);  // 序列化值
        }
    }

    // 反序列化 std::map
    template <typename K, typename V>
    void deserialize(std::map<K, V>& map, std::ifstream& ifs) {
        size_t size;
        ifs.read(reinterpret_cast<char*>(&size), sizeof(size));  // 读取容器大小
        for (size_t i = 0; i < size; ++i) {
            K key;
            V value;
            deserialize(key, ifs);  // 反序列化键
            deserialize(value, ifs);  // 反序列化值
            map[key] = value;  // 插入到 map 中
        }
    }

    // 序列化 std::set
    template <typename T>
    void serialize(const std::set<T>& set, std::ofstream& ofs) {
        size_t size = set.size();
        ofs.write(reinterpret_cast<const char*>(&size), sizeof(size));  // 写入容器大小
        for (const auto& element : set) {
            serialize(element, ofs);  // 递归序列化每个元素
        }
    }

    // 反序列化 std::set
    template <typename T>
    void deserialize(std::set<T>& set, std::ifstream& ifs) {
        size_t size;
        ifs.read(reinterpret_cast<char*>(&size), sizeof(size));  // 读取容器大小
        for (size_t i = 0; i < size; ++i) {
            T element;
            deserialize(element, ifs);  // 反序列化每个元素
            set.insert(element);  // 插入到 set 中
        }
    }

    // 序列化 std::list
    template <typename T>
    void serialize(const std::list<T>& list, std::ofstream& ofs) {
        size_t size = list.size();
        ofs.write(reinterpret_cast<const char*>(&size), sizeof(size));  // 写入容器大小
        for (const auto& element : list) {
            serialize(element, ofs);  // 递归序列化每个元素
        }
    }

    // 反序列化 std::list
    template <typename T>
    void deserialize(std::list<T>& list, std::ifstream& ifs) {
        size_t size;
        ifs.read(reinterpret_cast<char*>(&size), sizeof(size));  // 读取容器大小
        for (size_t i = 0; i < size; ++i) {
            T element;
            deserialize(element, ifs);  // 反序列化每个元素
            list.push_back(element);  // 插入到 list 中
        }
    }
    
    // 序列化 std::unique_ptr
    template <typename T>
    void serialize(const std::unique_ptr<T>& ptr, std::ofstream& ofs) {
        bool is_null = !ptr;
        ofs.write(reinterpret_cast<const char*>(&is_null), sizeof(is_null));
        if (!is_null) {
            serialize(*ptr, ofs);
        }
    }

    // 反序列化 std::unique_ptr
    template <typename T>
    void deserialize(std::unique_ptr<T>& ptr, std::ifstream& ifs) {
        bool is_null = false;
        ifs.read(reinterpret_cast<char*>(&is_null), sizeof(is_null));
        if (is_null) {
            ptr.reset();
        } else {
            ptr = std::make_unique<T>();
            deserialize(*ptr, ifs);
        }
    }
}  // namespace BinarySerialization

#endif  // BINARY_SERIALIZATION_H