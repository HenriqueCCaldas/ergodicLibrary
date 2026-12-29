#include "../include/classicMaps1D.h"
#include <filesystem>
#include <fstream>
#include <memory>


//Logistic Map
LogisticMap::LogisticMap(real r): Map1D("logisticMap", {r}), r_(params()[0]){
    //Throw exception in case parameter is out of bounds
    if (r > 4 || r < 0){
        throw std::invalid_argument("parameter r must be between 0 and 4.0");
    }
}

void writeCSV(const std::string& path, const std::vector<real>& data) {
    std::filesystem::path fullPath = std::string(DATA_DIR) + path;
    std::filesystem::create_directories(fullPath.parent_path());
    std::ofstream f(fullPath);
    for (int i = 0; i < (int)data.size(); i++)
        f << i << "," << data[i] << "\n";
}

