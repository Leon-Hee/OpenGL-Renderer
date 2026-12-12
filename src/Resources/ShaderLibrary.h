#pragma once 
#include "Shader.h"
#include <memory>
#include <vector>
#include <string>

class ShaderLibrary
{
public:
    struct Entry{
        std::string name;
        std::unique_ptr<Shader> shader;
    };
    void Add(const std::string& name, const std::string& vertName, const std::string& fragName) {
        m_Entries.push_back({name, std::make_unique<Shader>(vertName, fragName)});
    }
    Shader& Get(int i) {
        return *m_Entries[i].shader;
    }
    const std::vector<Entry>& GetEntries() const {
        return m_Entries;
    }
private:
    std::vector<Entry> m_Entries;
};


