#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <map>
#include <set>
#include <type_traits>
#include "tinyxml2.h"

struct MyStruct {
    int a;
    double b;
    std::string c;
    std::map<int, std::string> d;
};

namespace Serialization_xml {

// 基础类型和std::string的序列化
template<typename T>
typename std::enable_if<std::is_arithmetic<T>::value, void>::type
serialize_to_xml(const T& value, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    elem->SetText(std::to_string(value).c_str());
    parent->InsertEndChild(elem);
}

void serialize_to_xml(const std::string& value, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    elem->SetText(value.c_str());
    parent->InsertEndChild(elem);
}

// pair序列化
template<typename T1, typename T2>
void serialize_to_xml(const std::pair<T1, T2>& p, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    serialize_to_xml(p.first, doc, elem, "first");
    serialize_to_xml(p.second, doc, elem, "second");
    parent->InsertEndChild(elem);
}

// vector/list序列化
template<typename Container>
typename std::enable_if<
    std::is_same<Container, std::vector<typename Container::value_type>>::value ||
    std::is_same<Container, std::list<typename Container::value_type>>::value,
    void>::type
serialize_to_xml(const Container& c, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    for (const auto& item : c) {
        serialize_to_xml(item, doc, elem, "item");
    }
    elem->SetAttribute("size", static_cast<int>(c.size()));
    parent->InsertEndChild(elem);
}

// set序列化
template<typename T>
void serialize_to_xml(const std::set<T>& s, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    for (const auto& item : s) {
        serialize_to_xml(item, doc, elem, "item");
    }
    elem->SetAttribute("size", static_cast<int>(s.size()));
    parent->InsertEndChild(elem);
}

// map序列化
template<typename K, typename V>
void serialize_to_xml(const std::map<K, V>& m, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    for (const auto& pair : m) {
        serialize_to_xml(pair, doc, elem, "pair");
    }
    elem->SetAttribute("size", static_cast<int>(m.size()));
    parent->InsertEndChild(elem);
}

// MyStruct序列化
void serialize_to_xml(const MyStruct& s, tinyxml2::XMLDocument& doc, tinyxml2::XMLElement* parent, const char* name) {
    tinyxml2::XMLElement* elem = doc.NewElement(name);
    serialize_to_xml(s.a, doc, elem, "a");
    serialize_to_xml(s.b, doc, elem, "b");
    serialize_to_xml(s.c, doc, elem, "c");
    serialize_to_xml(s.d, doc, elem, "d");
    parent->InsertEndChild(elem);
}

// 顶层接口
template<typename T>
void serialize_to_xml(const T& obj, const std::string& xml_filename) {
    tinyxml2::XMLDocument doc;
    tinyxml2::XMLElement* root = doc.NewElement("Xml_Serialization");
    doc.InsertFirstChild(root);
    serialize_to_xml(obj, doc, root, "object");
    doc.SaveFile(xml_filename.c_str());
}

// -------------------- 反序列化 --------------------

// 基础类型和std::string的反序列化
template<typename T>
typename std::enable_if<std::is_arithmetic<T>::value, void>::type
deserialize_from_xml(T& value, tinyxml2::XMLElement* elem) {
    if (elem && elem->GetText()) {
        value = static_cast<T>(std::stod(elem->GetText()));
    }
}

void deserialize_from_xml(std::string& value, tinyxml2::XMLElement* elem) {
    if (elem && elem->GetText()) {
        value = elem->GetText();
    }
}

// pair反序列化
template<typename T1, typename T2>
void deserialize_from_xml(std::pair<T1, T2>& p, tinyxml2::XMLElement* elem) {
    deserialize_from_xml(p.first, elem->FirstChildElement("first"));
    deserialize_from_xml(p.second, elem->FirstChildElement("second"));
}

// vector/list反序列化
template<typename Container>
typename std::enable_if<
    std::is_same<Container, std::vector<typename Container::value_type>>::value ||
    std::is_same<Container, std::list<typename Container::value_type>>::value,
    void>::type
deserialize_from_xml(Container& c, tinyxml2::XMLElement* elem) {
    c.clear();
    for (tinyxml2::XMLElement* item = elem->FirstChildElement("item"); item; item = item->NextSiblingElement("item")) {
        typename Container::value_type v;
        deserialize_from_xml(v, item);
        c.insert(c.end(), v);
    }
}

// set反序列化
template<typename T>
void deserialize_from_xml(std::set<T>& s, tinyxml2::XMLElement* elem) {
    s.clear();
    for (tinyxml2::XMLElement* item = elem->FirstChildElement("item"); item; item = item->NextSiblingElement("item")) {
        T v;
        deserialize_from_xml(v, item);
        s.insert(v);
    }
}

// map反序列化
template<typename K, typename V>
void deserialize_from_xml(std::map<K, V>& m, tinyxml2::XMLElement* elem) {
    m.clear();
    for (tinyxml2::XMLElement* pairElem = elem->FirstChildElement("pair"); pairElem; pairElem = pairElem->NextSiblingElement("pair")) {
        std::pair<K, V> p;
        deserialize_from_xml(p, pairElem);
        m.insert(p);
    }
}

// MyStruct反序列化
void deserialize_from_xml(MyStruct& s, tinyxml2::XMLElement* elem) {
    deserialize_from_xml(s.a, elem->FirstChildElement("a"));
    deserialize_from_xml(s.b, elem->FirstChildElement("b"));
    deserialize_from_xml(s.c, elem->FirstChildElement("c"));
    deserialize_from_xml(s.d, elem->FirstChildElement("d"));
}

// 顶层接口
template<typename T>
void deserialize_from_xml(T& obj, const std::string& xml_filename) {
    tinyxml2::XMLDocument doc;
    if (doc.LoadFile(xml_filename.c_str()) != tinyxml2::XML_SUCCESS) {
        throw std::runtime_error("Failed to load XML file.");
    }
    tinyxml2::XMLElement* root = doc.FirstChildElement("Xml_Serialization");
    if (!root) throw std::runtime_error("Invalid XML format");
    tinyxml2::XMLElement* objElem = root->FirstChildElement("object");
    if (!objElem) throw std::runtime_error("No object element found in XML");
    deserialize_from_xml(obj, objElem);
}

} // namespace Serialization_xml