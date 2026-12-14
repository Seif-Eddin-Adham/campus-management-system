#pragma once

#include <string>

// Minimal JSON writer for the web API: write values in order and it adds
// the commas. No parsing is needed because requests arrive as form fields.
class JsonWriter {
public:
    JsonWriter& beginObject();
    JsonWriter& endObject();
    JsonWriter& beginArray();
    JsonWriter& endArray();

    // Writes "name": and expects a value next.
    JsonWriter& key(const std::string& name);

    JsonWriter& value(const std::string& text);
    JsonWriter& value(const char* text);
    JsonWriter& value(int number);
    JsonWriter& value(bool flag);

    const std::string& str() const;

private:
    void separate();

    std::string out_;
    bool needComma_ = false;
};
