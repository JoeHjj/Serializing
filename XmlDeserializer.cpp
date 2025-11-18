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

#include "XMLDeserializer.h"
#include <iostream>
#include <stdexcept>

std::string XmlDeserializer::deserialize(const std::string& fileName)
{
    XML rootXml = loadXmlFromFile(fileName);
    XML parsedXml;
    auto root = rootXml.document_element();
    parseXml(root, fileName);
    parsedXml.document_element() = root;
    std::cout << "Deserialized data: " << std::endl;
    printXml(root, 4);
    return parsedXml.document_element().text().get();
}

void XmlDeserializer::parseXml(XMLNode& node, const std::string& parentPath)
{
    if (!node)
    {
        throw std::runtime_error("Invalid XML node at " + parentPath);
    }

    XML parsedNode;
    XMLNode parsedElement = parsedNode.append_copy(node);

    for (XMLNode child : node.children())
    {
        std::string childPath = parentPath + "." + child.name();

        if (std::string(child.name()) == "url")
        {
            std::string url = child.text().get();
            XML nestedXml = loadXmlFromFile(url);
            auto nested = nestedXml.document_element();
            parseXml(nested, childPath);
            parsedElement = parsedElement.append_copy(nested);
            // printXml(nested, 4);
        }
        else
        {
            parseXml(child, childPath);
            parsedElement = parsedElement.append_copy(child);
            // printXml(child, 4);
        }
    }
    node = parsedElement;
    printXml(parsedElement, 4);
}

XML XmlDeserializer::loadXmlFromFile(const std::string& fileName)
{
    std::cout << "Loading XML from file: " << fileName << std::endl;
    XML xml;
    pugi::xml_parse_result result = xml.load_file(fileName.c_str());
    if (!result)
    {
        throw std::runtime_error("Unable to open file for reading: " + fileName);
    }
    std::cout << "Successfully loaded XML from file: " << fileName << std::endl;
    return xml;
}

void XmlDeserializer::printXml(const XMLNode& node, int indent) const
{
    std::cout << std::string(indent, ' ') << node.name();
    for (auto attr = node.first_attribute(); attr; attr = attr.next_attribute())
    {
        std::cout << " " << attr.name() << "=\"" << attr.value() << "\"";
    }
    std::cout << ": " << node.child_value() << std::endl;

    for (XMLNode child : node.children())
    {
        printXml(child, indent + 4);
    }
}
