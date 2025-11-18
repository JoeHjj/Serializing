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

#include "JSONSerializer.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

void JsonSerializer::serialize(const std::string& rootFileName, const std::string& jsonString)
{
    try {
        Json json = Json::parse(jsonString);

        saveJsonToFile(json, rootFileName);

        for (const auto& [url, nestedJson] : nestedJsonMap)
        {
            saveJsonToFile(nestedJson, url+".json");
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error parsing JSON string: " << e.what() << std::endl;
        throw;
    }
}

void JsonSerializer::serializeJson(const Json& json, const std::string& fileName)
{
    saveJsonToFile(json, fileName);

    if (json.is_object())
    {
        for (auto it = json.begin(); it != json.end(); ++it)
        {
            if (it.key() == "url" && json.contains("isContainer") && json["isContainer"].get<bool>()) {
                std::string url = it.value();
                if (nestedJsonMap.find(url) != nestedJsonMap.end())
                {
                    serializeJson(nestedJsonMap[url], url);
                }
            }
        }
    }
}

void JsonSerializer::saveJsonToFile(const Json& json, const std::string& fileName)
{
    std::ofstream file(fileName);
    if (file.is_open())
    {
        file << json.dump(4);
        file.close();
        std::cout << "Successfully saved JSON to file: " << fileName << std::endl;
    }
    else
    {
        throw std::runtime_error("Unable to open file for writing: " + fileName);
    }
}

void JsonSerializer::SetNestedJsonMap(const std::unordered_map<std::string, Json> &newNestedJsonMap)
{
    nestedJsonMap = newNestedJsonMap;
}
