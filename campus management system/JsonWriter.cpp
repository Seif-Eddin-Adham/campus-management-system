#include "JsonWriter.hpp"

#include <cstdio>

using namespace std;

namespace {

string escape(const string& text) {
    string escaped;
    for (char c : text) {
        switch (c) {
        case '"': escaped += "\\\""; break;
        case '\\': escaped += "\\\\"; break;
        case '\n': escaped += "\\n"; break;
        case '\r': escaped += "\\r"; break;
        case '\t': escaped += "\\t"; break;
        default:
            if (static_cast<unsigned char>(c) < 0x20) {
                char code[8];
                snprintf(code, sizeof(code), "\\u%04x", c);
                escaped += code;
            } else {
                escaped += c;
            }
        }
    }
    return escaped;
}

}

void JsonWriter::separate() {
    if (needComma_) {
        out_ += ',';
    }
}

JsonWriter& JsonWriter::beginObject() {
    separate();
    out_ += '{';
    needComma_ = false;
    return *this;
}

JsonWriter& JsonWriter::endObject() {
    out_ += '}';
    needComma_ = true;
    return *this;
}

JsonWriter& JsonWriter::beginArray() {
    separate();
    out_ += '[';
    needComma_ = false;
    return *this;
}

JsonWriter& JsonWriter::endArray() {
    out_ += ']';
    needComma_ = true;
    return *this;
}

JsonWriter& JsonWriter::key(const string& name) {
    separate();
    out_ += '"' + escape(name) + "\":";
    needComma_ = false;
    return *this;
}

JsonWriter& JsonWriter::value(const string& text) {
    separate();
    out_ += '"' + escape(text) + '"';
    needComma_ = true;
    return *this;
}

JsonWriter& JsonWriter::value(const char* text) {
    return value(string(text));
}

JsonWriter& JsonWriter::value(int number) {
    separate();
    out_ += to_string(number);
    needComma_ = true;
    return *this;
}

JsonWriter& JsonWriter::value(bool flag) {
    separate();
    out_ += flag ? "true" : "false";
    needComma_ = true;
    return *this;
}

const string& JsonWriter::str() const {
    return out_;
}
