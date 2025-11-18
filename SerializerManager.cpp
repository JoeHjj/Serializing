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

#include "SerializerManager.h"

SerializerManager::SerializerManager(std::shared_ptr<SerializerFactory> factory, std::shared_ptr<ErrorHandler> errorHandler)
    : factory(factory), errorHandler(errorHandler) {}


void SerializerManager::registerSerializer(SerializationFormat format)
{
    serializers[format] = factory->createSerializer(format);
}

std::shared_ptr<ISerializer> SerializerManager::getSerializer(SerializationFormat format)
{
    auto it = serializers.find(format);
    if (it != serializers.end())
    {
        return it->second;
    }
    registerSerializer(format);
    return getSerializer(format);
}
void SerializerManager::serialize(const std::string& fileName, const std::string& data, SerializationFormat format)
{
    getSerializer(format)->serialize(fileName, data);
}
