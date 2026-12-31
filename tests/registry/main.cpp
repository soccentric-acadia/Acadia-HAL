// tests/registry/main.cpp — IVV-008: HAL server registry parity with
// protos/registry/modules.yaml. Every registry module id must be registered in
// CreateDefaultRegistry(), expose a proto package and a modes list, and no
// extra module may exist in the registry that modules.yaml does not declare.
#include "server/module_registry_all.h"
#include "hal_service.pb.h"

#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

namespace {
std::set<std::string> yaml_ids(const std::string& path) {
    std::set<std::string> ids;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        auto pos = line.find("- id:");
        if (pos != std::string::npos) {
            std::string id = line.substr(pos + 5);
            id.erase(0, id.find_first_not_of(" \t\"'"));
            id.erase(id.find_last_not_of(" \t\"'\r") + 1);
            if (!id.empty()) ids.insert(id);
        }
    }
    return ids;
}
} // namespace

int main() {
    auto reg = hal::server::CreateDefaultRegistry();
    auto infos = reg->ListAll();
    std::set<std::string> registered;
    int failures = 0;
    for (const auto& info : infos) {
        registered.insert(info.id());
        if (info.proto_package().empty()) {
            std::cerr << "FAIL: " << info.id() << " has no proto_package\n";
            ++failures;
        }
        if (info.modes_size() == 0) {
            std::cerr << "FAIL: " << info.id() << " has no modes\n";
            ++failures;
        }
        if (info.version() <= 0) {
            std::cerr << "FAIL: " << info.id() << " has no version\n";
            ++failures;
        }
    }
    auto declared = yaml_ids(MODULES_YAML_PATH);
    if (declared.empty()) {
        std::cerr << "FAIL: could not read " MODULES_YAML_PATH "\n";
        return 1;
    }
    for (const auto& id : declared) {
        if (!registered.count(id)) {
            std::cerr << "FAIL: modules.yaml id '" << id << "' not in HAL server registry\n";
            ++failures;
        }
    }
    for (const auto& id : registered) {
        if (!declared.count(id)) {
            std::cerr << "FAIL: HAL server registry id '" << id << "' not in modules.yaml\n";
            ++failures;
        }
    }
    if (failures == 0) {
        std::cout << "PASS: " << registered.size() << " modules match modules.yaml\n";
    }
    return failures == 0 ? 0 : 1;
}
