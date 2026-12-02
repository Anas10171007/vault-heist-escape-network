#include "util/Json.h"
#include <cstdio>
#include <cstring>

bool JsonDoc::loadFile(const char* path, std::string& out) {
    FILE* f = std::fopen(path, "rb");
    if (!f) {
        return false;
    }
    out = "";
    char buf[1024];
    size_t n;
    while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
        out.append(buf, n);
    }
    std::fclose(f);
    return true;
}

void JsonDoc::fail(const char* msg) {
    if (err.empty()) {
        err = msg;
        errPos = pos;
    }
}

void JsonDoc::skipWs() {
    int len = (int)src->size();
    while (pos < len) {
        char c = (*src)[pos];
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
            pos++;
        } else {
            break;
        }
    }
}

int JsonDoc::newNode(int type) {
    if (count >= MAX_NODES) {
        fail("too many nodes");
        return -1;
    }
    JsonNode& n = nodes[count];
    n.type = type;
    n.intVal = 0;
    n.first = -1;
    n.next = -1;
    n.str = "";
    n.key = "";
    return count++;
}

bool JsonDoc::parse(const std::string& text) {
    count = 0;
    rootNode = -1;
    err = "";
    errPos = -1;
    src = &text;
    pos = 0;
    if (text.size() >= 3 && (unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF) {
        pos = 3;
    }
    int r = parseValue(0);
    if (r >= 0) {
        skipWs();
        if (pos < (int)text.size()) {
            fail("extra text after value");
            r = -1;
        }
    }
    src = nullptr;
    if (r < 0) {
        count = 0;
        return false;
    }
    rootNode = r;
    return true;
}

bool JsonDoc::parseString(std::string& out) {
    int len = (int)src->size();
    pos++;
    out = "";
    while (true) {
        if (pos >= len) {
            fail("unterminated string");
            return false;
        }
        char c = (*src)[pos++];
        if (c == '"') {
            return true;
        }
        if (c == '\\') {
            if (pos >= len) {
                fail("unterminated string");
                return false;
            }
            char e = (*src)[pos++];
            if (e == 'n') {
                out += '\n';
            } else if (e == 't') {
                out += '\t';
            } else if (e == '"' || e == '\\' || e == '/') {
                out += e;
            } else {
                pos--;
                fail("bad escape");
                return false;
            }
        } else {
            out += c;
        }
    }
}

int JsonDoc::parseNumber() {
    int len = (int)src->size();
    bool neg = false;
    if ((*src)[pos] == '-') {
        neg = true;
        pos++;
    }
    if (pos >= len || (*src)[pos] < '0' || (*src)[pos] > '9') {
        fail("digit expected");
        return -1;
    }
    int digits = 0;
    long v = 0;
    while (pos < len && (*src)[pos] >= '0' && (*src)[pos] <= '9') {
        v = v * 10 + ((*src)[pos] - '0');
        pos++;
        digits++;
        if (digits > 9) {
            fail("number too large");
            return -1;
        }
    }
    if (pos < len && ((*src)[pos] == '.' || (*src)[pos] == 'e' || (*src)[pos] == 'E')) {
        fail("only integers are supported");
        return -1;
    }
    int node = newNode(JsonType::INT);
    if (node < 0) {
        return -1;
    }
    nodes[node].intVal = (int)(neg ? -v : v);
    return node;
}

int JsonDoc::parseLiteral(const char* word, int type, int value) {
    int n = (int)std::strlen(word);
    if (src->compare(pos, n, word) != 0) {
        fail("bad literal");
        return -1;
    }
    pos += n;
    int node = newNode(type);
    if (node < 0) {
        return -1;
    }
    nodes[node].intVal = value;
    return node;
}

int JsonDoc::parseValue(int depth) {
    if (depth > MAX_DEPTH) {
        fail("nesting too deep");
        return -1;
    }
    skipWs();
    int len = (int)src->size();
    if (pos >= len) {
        fail("unexpected end of text");
        return -1;
    }
    char c = (*src)[pos];
    if (c == '{' || c == '[') {
        bool isObj = c == '{';
        char close = isObj ? '}' : ']';
        pos++;
        int node = newNode(isObj ? JsonType::OBJECT : JsonType::ARRAY);
        if (node < 0) {
            return -1;
        }
        skipWs();
        if (pos < len && (*src)[pos] == close) {
            pos++;
            return node;
        }
        int last = -1;
        while (true) {
            std::string key;
            if (isObj) {
                skipWs();
                if (pos >= len || (*src)[pos] != '"') {
                    fail("expected a quoted key");
                    return -1;
                }
                if (!parseString(key)) {
                    return -1;
                }
                skipWs();
                if (pos >= len || (*src)[pos] != ':') {
                    fail("expected :");
                    return -1;
                }
                pos++;
            }
            int child = parseValue(depth + 1);
            if (child < 0) {
                return -1;
            }
            nodes[child].key = key;
            if (last < 0) {
                nodes[node].first = child;
            } else {
                nodes[last].next = child;
            }
            last = child;
            skipWs();
            if (pos < len && (*src)[pos] == ',') {
                pos++;
                continue;
            }
            if (pos < len && (*src)[pos] == close) {
                pos++;
                return node;
            }
            fail(isObj ? "expected , or }" : "expected , or ]");
            return -1;
        }
    }
    if (c == '"') {
        int node = newNode(JsonType::STRING);
        if (node < 0) {
            return -1;
        }
        if (!parseString(nodes[node].str)) {
            return -1;
        }
        return node;
    }
    if (c == '-' || (c >= '0' && c <= '9')) {
        return parseNumber();
    }
    if (c == 't') {
        return parseLiteral("true", JsonType::BOOL, 1);
    }
    if (c == 'f') {
        return parseLiteral("false", JsonType::BOOL, 0);
    }
    if (c == 'n') {
        return parseLiteral("null", JsonType::NULLV, 0);
    }
    fail("unexpected character");
    return -1;
}

int JsonDoc::root() const {
    return rootNode;
}

const std::string& JsonDoc::error() const {
    return err;
}

int JsonDoc::errorPos() const {
    return errPos;
}

int JsonDoc::type(int n) const {
    if (n < 0 || n >= count) {
        return -1;
    }
    return nodes[n].type;
}

int JsonDoc::intValue(int n) const {
    if (n < 0 || n >= count) {
        return 0;
    }
    return nodes[n].intVal;
}

std::string JsonDoc::strValue(int n) const {
    if (n < 0 || n >= count) {
        return "";
    }
    return nodes[n].str;
}

int JsonDoc::find(int obj, const char* key) const {
    if (obj < 0 || obj >= count || nodes[obj].type != JsonType::OBJECT) {
        return -1;
    }
    for (int c = nodes[obj].first; c >= 0; c = nodes[c].next) {
        if (nodes[c].key == key) {
            return c;
        }
    }
    return -1;
}

bool JsonDoc::has(int obj, const char* key) const {
    return find(obj, key) >= 0;
}

int JsonDoc::getInt(int obj, const char* key, int def) const {
    int n = find(obj, key);
    if (n < 0 || nodes[n].type != JsonType::INT) {
        return def;
    }
    return nodes[n].intVal;
}

bool JsonDoc::getBool(int obj, const char* key, bool def) const {
    int n = find(obj, key);
    if (n < 0 || nodes[n].type != JsonType::BOOL) {
        return def;
    }
    return nodes[n].intVal != 0;
}

std::string JsonDoc::getString(int obj, const char* key, const std::string& def) const {
    int n = find(obj, key);
    if (n < 0 || nodes[n].type != JsonType::STRING) {
        return def;
    }
    return nodes[n].str;
}

int JsonDoc::arrayCount(int arr) const {
    if (arr < 0 || arr >= count || nodes[arr].type != JsonType::ARRAY) {
        return 0;
    }
    int k = 0;
    for (int c = nodes[arr].first; c >= 0; c = nodes[c].next) {
        k++;
    }
    return k;
}

int JsonDoc::arrayAt(int arr, int i) const {
    if (i < 0 || arr < 0 || arr >= count || nodes[arr].type != JsonType::ARRAY) {
        return -1;
    }
    int c = nodes[arr].first;
    while (c >= 0 && i > 0) {
        c = nodes[c].next;
        i--;
    }
    return c;
}