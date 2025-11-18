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

#include "JSONDeserializer.h"
#include <fstream>
#include <stdexcept>

std::string JsonDeserializer::deserialize(const std::string& fileName)
{
    Json rootJson = loadJsonFromFile(fileName);
    Json parsedJson = parseJson(rootJson, fileName);
    return parsedJson.dump(4);
}

Json JsonDeserializer::parseJson(const Json& json, const std::string& parentPath)
{
    if (json.is_primitive())
    {
        return json;
    }
    else if (json.is_array())
    {
        Json parsedArray = Json::array();
        for (size_t i = 0; i < json.size(); ++i)
        {
            parsedArray.push_back(parseJson(json[i], parentPath + "[" + std::to_string(i) + "]"));
        }
        return parsedArray;
    }
    else if (json.is_object())
    {
        Json parsedObject = Json::object();
        for (auto it = json.begin(); it != json.end(); ++it)
        {
            std::string currentPath = parentPath.empty() ? it.key() : parentPath + "." + it.key();
            if (it.key() == "url" && json.contains("isContainer") && json["isContainer"].get<bool>())
            {
                std::string url = it.value();
                Json nestedJson = loadJsonFromFile(url);
                nestedJsonMap[url] = parseJson(nestedJson, currentPath);
                parsedObject["url"] = url;
            }
            else
            {
                parsedObject[it.key()] = parseJson(it.value(), currentPath);
            }
        }
        return parsedObject;
    }
    throw std::runtime_error("Unsupported JSON type at " + parentPath);
}

Json JsonDeserializer::loadJsonFromFile(const std::string& fileName)
{
    std::ifstream file(fileName);
    if (file.is_open())
    {
        std::string jsonString((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        file.close();
        return Json::parse(jsonString);
    }
    else
        throw std::runtime_error("Unable to open file for reading: " + fileName);
}

std::unordered_map<std::string, Json> JsonDeserializer::GetNestedJsonMap() const
{
    return nestedJsonMap;
}

Json JsonDeserializer::getJsonByUrl(const std::string& url)
{
    if (nestedJsonMap.find(url) != nestedJsonMap.end())
        return nestedJsonMap[url];
    else
        throw std::runtime_error("No JSON found for the given URL: " + url);
}
