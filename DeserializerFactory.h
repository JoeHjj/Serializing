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

#include "SerializationFormat.h"
#include "IDeserializer.h"
#include "JSONDeserializer.h"
#include "XMLDeserializer.h"
#include "CSVDeserializer.h"
#include "DeserializerEncryptionDecorator.h"
#include "CustomDeserializer.h"
#include <memory>

class DeserializerFactory {
public:
    std::shared_ptr<IDeserializer> createDeserializer(SerializationFormat format)
    {
        switch (format)
        {
            case SerializationFormat::JSON:
                return std::make_shared<JsonDeserializer>();
            case SerializationFormat::XML:
                return std::make_shared<XmlDeserializer>();
            case SerializationFormat::CSV:
                return std::make_shared<CSVDeserializer>();
            case SerializationFormat::Custom:
                return std::make_shared<CustomDeserializer>();
            case SerializationFormat::Encrypted:
                return std::make_shared<DeserializerEncryptionDecorator>(std::make_shared<CustomDeserializer>());

            default:
                throw std::invalid_argument("Unsupported deserialization format");
        }
    }
};

