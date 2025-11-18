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

#ifndef CACHE_H
#define CACHE_H

#include <unordered_map>
#include <mutex>
#include <optional>

template<typename Key, typename Value>
class Cache {
public:
    void insert(const Key& key, const Value& value) {
        std::lock_guard<std::mutex> lock(mutex);
        cache[key] = value;
    }

    std::optional<Value> get(const Key& key) {
        std::lock_guard<std::mutex> lock(mutex);
        auto it = cache.find(key);
        if (it != cache.end()) {
            return it->second;
        }
        return std::nullopt;
    }

    void remove(const Key& key) {
        std::lock_guard<std::mutex> lock(mutex);
        cache.erase(key);
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mutex);
        cache.clear();
    }

private:
    std::unordered_map<Key, Value> cache;
    std::mutex mutex;
};

#endif // CACHE_H
