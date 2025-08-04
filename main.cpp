#include <filesystem>
#include <fstream>
#include <functional>
#include <format>
#include <string>
#include "pugixml.hpp"

#include "base64.h"
#include "mime.h"

std::hash<std::string> hash;
std::filesystem::path directory;

int saveBase64Asset(const pugi::xml_node node) {
    std::string contentType = node.attribute("xmime:contentType").value();
    std::string extension = ".bin";

    if (mimeMap.contains(contentType)) {
        extension = mimeMap[contentType];
    }

    std::string value = node.child_value();
    std::string data = base64_decode(value, true);
    size_t dataHash = hash(data);
    std::string name = std::format("{:x}", dataHash);

    std::filesystem::path path{"./" + directory.string() + "/" + name + extension};

    std::ofstream file(path);
    file.write(data.c_str(), data.size());
    file.close();

    return 0;
}

struct treeWalker final : pugi::xml_tree_walker
{
    bool for_each(pugi::xml_node& node) override {
        const std::string name = node.name();
        if (name == "binary") saveBase64Asset(node);

        return true; // continue traversal
    }
};

int main(const int argc, char* argv[]) {
    pugi::xml_document doc;

    if (argc < 2) {
        return -1;
    }

    for (int itr = 1; itr < argc; itr++) {
        const std::filesystem::path input(argv[itr]);
        pugi::xml_parse_result result = doc.load_file(input.c_str());

        if (!result) {
            return -1;
        }

        std::string directoryName = std::format("./{}_files", input.filename().string());
        directory = std::filesystem::path(directoryName);
        if (!std::filesystem::exists(directory)) {
            std::filesystem::create_directory(directory);
        }

        treeWalker walker;
        doc.traverse(walker);
    }

    return 0;
}