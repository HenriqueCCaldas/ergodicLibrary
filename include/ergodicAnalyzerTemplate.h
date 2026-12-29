#pragma once
#include "mapTemplate.h"
#include <functional>
#include <limits>
#include <cmath>
#include <numeric>
#include <stdexcept>

// Histogram with recusrive definition: hist[a] in 1D, hist[a][b] in 2D, hist[a][b][c] in 3D...

template <size_t dim> struct Histogram{
    using type = std::vector<typename Histogram<dim - 1>::type>;
    // Histogram with the given number of bins per dimension, all set to zero
    static type zeros(int bins) { return type(bins, Histogram<dim - 1>::zeros(bins)); }
};
// Plain vector of histogram
template <> struct Histogram<1>{
    using type = std::vector<real>;
    static type zeros(int bins) { return type(bins, real("0")); }
};
// Access the cell hist[bin[0]][bin[1]]...[bin[dim-1]], going down one level of nesting per call.
// Call it as cell<0>(hist, bin)
template <size_t level, size_t dim, typename H>
real& cell(H& hist, const std::array<size_t, dim>& bin){
    if constexpr (level + 1 == dim){
        return hist[bin[level]];
    
    }    else{
        return cell<level + 1>(hist[bin[level]], bin);
    }
}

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
        // Invariant measure: joint histogram of orbit visits over the box [xmin, xmax].
        // In 2D: hist[a][b] is the cell with x[0] in bin a and x[1] in bin b. In 1D: hist[a]
        // Each entry is the fraction of the N iterates in that cell (the sum is < 1 if the orbit leaves the box)
        typename Histogram<dim>::type invariantMeasure(typename Map<dim>::point x0, int N, int bins) const;
        

};

using Analyzer1D = Analyzer<1>;
using Analyzer2D = Analyzer<2>;
