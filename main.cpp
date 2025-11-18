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

#include "SerializerFactory.h"
#include "DeserializerEncryptionDecorator.h"
#include "DeserializerFactory.h"
#include "SerializerManager.h"
#include "DeserializerManager.h"
#include "ConsoleErrorHandler.h"
#include <iostream>
#include <memory>

int main() {
    // Create serializer and deserializer factories
    auto serializerFactory = std::make_shared<SerializerFactory>();
    auto deserializerFactory = std::make_shared<DeserializerFactory>();
    auto errorHandler = std::make_shared<ConsoleErrorHandler>();

    // Create serializer and deserializer managers
    auto serializerManager = std::make_shared<SerializerManager>(serializerFactory, errorHandler);
    auto deserializerManager = std::make_shared<DeserializerManager>(deserializerFactory, errorHandler);

    // Register custom serializers and deserializers
    serializerManager->registerSerializer(SerializationFormat::Custom);
    deserializerManager->registerDeserializer(SerializationFormat::Custom);

    // Register custom serializers and deserializers
    serializerManager->registerSerializer(SerializationFormat::Encrypted);
    deserializerManager->registerDeserializer(SerializationFormat::Encrypted);
/*
    // Data to serialize
    std::string dataToSerialize = "This is some custom data fjqkjklzqnez<qdn zdnzdklzndlkdz zdnlkZDLKznd";

    // Serialize the data
    try {
        serializerManager->serialize("output_custom.txt", dataToSerialize, SerializationFormat::Encrypted);
        std::cout << "Data serialized successfully" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Serialization error: " << e.what() << std::endl;
    }

    // Deserialize the data
    try {
        std::string deserializedData = deserializerManager->deserialize("output_custom.txt", SerializationFormat::Encrypted);
        std::cout << "Deserialized data: " << deserializedData << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Deserialization error: " << e.what() << std::endl;
    }
*/
    std::string deserializedData;
    std::string fileName = "Json1.json";
    try {
        deserializedData = deserializerManager->deserialize(fileName, SerializationFormat::JSON);
        std::cout << "Deserialized data: " << deserializedData << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Deserialization error: " << e.what() << std::endl;
    }
    auto jsonDeserializer = deserializerManager->getDeserializer(SerializationFormat::JSON);
    auto jsonDes = static_cast<JsonDeserializer*>(jsonDeserializer.get());
    JsonSerializer serializer;
    serializer.SetNestedJsonMap(jsonDes->GetNestedJsonMap());
    serializer.serialize("output.json", deserializedData);
    // try {
    //     std::string deserializedData = deserializerManager->deserialize("Xml1.xml", SerializationFormat::XML);
    //     //std::cout << "Deserialized data: " << deserializedData << std::endl;
    // } catch (const std::exception& e) {
    //     std::cerr << "Deserialization error: " << e.what() << std::endl;
    // }
    // // Deserialize JSON data from file
    // JsonDeserializer jsonDeserializer;
    // try {
    //     std::string deserializedData = jsonDeserializer.deserialize(fileName);
    //     std::cout << "Deserialized JSON from " << fileName << ":\n"
    //               << deserializedData << std::endl;
    // } catch (const std::exception& e) {
    //     std::cerr << "Deserialization error: " << e.what() << std::endl;
    // }

    return 0;
}
// #include <iostream>
// #include <nlohmann/json.hpp>

// using Json = nlohmann::json;

// Json mergeJson(const Json& lhs, const Json& rhs, const std::string& containerKey);

// int main() {
//     // Sample JSON objects
//     Json json1 = {
//         {"name", "John"},
//         {"age", 30},
//         {"address", {
//                         {"city", "New York"},
//                         {"zipcode", "10001"}
//                     }},
//         {"skills", {"C++", "Python"}}
//     };

//     Json json2 = {
//         {"age", 31},
//         {"address", {
//                         {"city", "Los Angeles"},
//                         {"state", "CA"}
//                     }},
//         {"projects", {"Project1", "Project2"}}
//     };

//     // Merge json1 and json2 with json2 as a new container
//     Json mergedJson = mergeJson(json1, json2, "nested_json2");

//     // Print the merged JSON
//     std::cout << mergedJson.dump(4) << std::endl;

//     return 0;
// }

// Json mergeJson(const Json& lhs, const Json& rhs, const std::string& containerKey) {
//     Json result = lhs;

//     // Create a new container in the result JSON object for the second JSON object
//     result[containerKey] = rhs;

//     return result;
// }
