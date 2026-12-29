#include "../include/classicMaps2D.h"
#include "../include/mapTemplate.h"
#include <filesystem>
#include <fstream>

Map2D::point HenonMap::iterate(point x) const {
    return {real("1") - alpha_ * x[0] * x[0] + x[1], beta_ * x[0]};
}

Map2D::matrix HenonMap::jacobian(point x) const {
    return {{
        {real("-2") * alpha_ * x[0], real("1")},
        {beta_, real("0")}
    }};
}

Map2D::point RulkovMap::iterate(point x) const {
    return{
        (alpha_ / (real("1") + (x[0]*x[0]))) + x[1],
        x[1] - mu_ * (x[0] - sigma_)
    };
}

Map2D::matrix RulkovMap::jacobian(point x) const{
    real denom = real("1") + x[0]*x[0];
    return {{
        {(-real("2")*alpha_*(x[0]/(denom*denom))), real("1")},
        {-mu_, real("1")}
    }};
}

template <size_t dim> void writeTrajectoryCSV(const std::string& path, const std::vector<typename Map<dim>::point>& orbit) {
    std::filesystem::path fullPath = std::string(DATA_DIR) + path;
    std::filesystem::create_directories(fullPath.parent_path());
    std::ofstream f(fullPath);

    f << "n";
    for (size_t d = 0; d < dim; d++) f << ",x" << d;
    f << "\n";

    for (size_t i = 0; i < orbit.size(); i++) {
        f << i;
        for (size_t d = 0; d < dim; d++){
            f << "," << orbit[i][d];
        }
        f << "\n";
    }
}

//To make sure the template defined in this cpp is available from main
template void writeTrajectoryCSV<2>(const std::string&, const std::vector<Map2D::point>&);
