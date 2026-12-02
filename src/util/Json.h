#pragma once
#include <string>

struct JsonType {
    static constexpr int NULLV = 0;
    static constexpr int BOOL = 1;
    static constexpr int INT = 2;
    static constexpr int STRING = 3;
    static constexpr int ARRAY = 4;
    static constexpr int OBJECT = 5;
};

struct JsonNode {
    int type;
    int intVal;
    int first;
    int next;
    std::string str;
    std::string key;
};

class JsonDoc {
public:
    static constexpr int MAX_NODES = 8192;
    static constexpr int MAX_DEPTH = 32;
    bool parse(const std::string& text);
    static bool loadFile(const char* path, std::string& out);
    int root() const;
    const std::string& error() const;
    int errorPos() const;
    int type(int n) const;
    int intValue(int n) const;
    std::string strValue(int n) const;
    int find(int obj, const char* key) const;
    bool has(int obj, const char* key) const;
    int getInt(int obj, const char* key, int def) const;
    bool getBool(int obj, const char* key, bool def) const;
    std::string getString(int obj, const char* key, const std::string& def) const;
    int arrayCount(int arr) const;
    int arrayAt(int arr, int i) const;
private:
    JsonNode nodes[MAX_NODES];
    int count = 0;
    int rootNode = -1;
    std::string err;
    int errPos = -1;
    const std::string* src = nullptr;
    int pos = 0;
    void fail(const char* msg);
    void skipWs();
    int newNode(int type);
    int parseValue(int depth);
    bool parseString(std::string& out);
    int parseNumber();
    int parseLiteral(const char* word, int type, int value);
};