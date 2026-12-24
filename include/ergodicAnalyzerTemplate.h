#pragma once
#include "mapTemplate.h"
#include <functional>
#include <limits>
#include <cmath>
#include <numeric>
#include <stdexcept>

template <size_t dim> class Analyzer{
    private:
        const Map<dim>& map_;
    public:
        explicit Analyzer(const Map<dim>& map): map_(map){};
        
        real birkhoffAverage(typename Map<dim>::point x0, int N,
            const std::function< real(typename Map<dim>::point)>& f) const;

        // Birkhoff average convergence: returns vector of running averages
        std::vector<real> birkhoffConvergence(typename Map<dim>::point x0, int N, const std::function<real(typename Map<dim>::point)>& f) const;

        //Trajectory divergence: log|x_n - y_n| for two orbits starting delta apart (x0, x0+delta).
        std::vector<real> trajectoryDivergence(typename Map<dim>::point x0, int N,typename Map<dim>::point delta) const;

        // Running Lyapunov spectrum (Benettin/QR method, justified by the Oseledets theorem).
        // Entry [n][k] is the estimate of the k-th exponent after n+1 steps, largest exponent first.   
        std::vector<std::array<real, dim>> lyapunovExponentConvergence(typename Map<dim>::point x0, int N) const;
        // Lyapunov spectrum after N steps: one exponent per dimension
        std::array<real, dim> lyapunovExponent(typename Map<dim>::point x0, int N) const;

};

using Analyzer1D = Analyzer<1>;
using Analyzer2D = Analyzer<2>;
