/*
    MIT License

    Copyright (c) 2025 Joseph Al Hajjar

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in
    all copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
    THE SOFTWARE.
*/

#pragma once

#include "IDeserializer.h"
#include <memory>

class DeserializerEncryptionDecorator : public IDeserializer {
    std::string xorEncryptDecrypt(const std::string& data, const std::string& key)
    {
        std::string result = data;
        for (size_t i = 0; i < data.size(); ++i)
        {
            result[i] = data[i] ^ key[i % key.size()];
        }
        return result;
    }
public:
    explicit DeserializerEncryptionDecorator(std::shared_ptr<IDeserializer> deserializer)
        : deserializer(std::move(deserializer)) {}

    std::string deserialize(const std::string& file) override
    {
        std::string data = deserializer->deserialize(file);
        return decrypt(data);
    }

private:
    std::shared_ptr<IDeserializer> deserializer;

    std::string decrypt(const std::string& data)
    {
        return  xorEncryptDecrypt(data, "encrypted");
    }
};
