#include "../include/ergodicAnalyzerTemplate.h"
#include "../include/mapTemplate.h"


template <size_t dim>
real Analyzer<dim>::birkhoffAverage(typename Map<dim>::point x0, int N,
    const std::function< real(typename Map<dim>::point)>& f) const{
//Copy what is already defined for 1D in ergodicAnalyzer.cpp
        real sum = real("0.0");
        typename Map<dim>::point x = x0;
        // Birkhoff average: (1/N) * sum_{n=0}^{N-1} f(T^n x0)
        for (int i = 0; i < N; i++) {
            sum += f(x);
            x = map_.iterate(x);
        }
        return sum / N;
}
// Birkhoff average convergence: returns vector of running averages
template <size_t dim>
std::vector<real> Analyzer<dim>::birkhoffConvergence(typename Map<dim>::point x0, int N, const std::function<real(typename Map<dim>::point)>& f) const{
        std::vector<real> running;
        running.reserve(N);
        real sum = real("0.0");
        typename Map<dim>::point x = x0;
        // Birkhoff average: (1/N) * sum_{n=0}^{N-1} f(T^n x0)
        for (int i = 0; i < N; i++) {
            sum += f(x);
            running.push_back(sum / (i+1));
            x = map_.iterate(x);
        }
        return running;
}

//Trajectory divergence: log|x_n - y_n| for two orbits starting delta apart (x0, x0+delta).
template <size_t dim>
std::vector<real> Analyzer<dim>::trajectoryDivergence(typename Map<dim>::point x0, int N,
    typename Map<dim>::point delta) const{
        std::vector<real> logseparation;
        logseparation.reserve(N);
        typename Map<dim>::point x = x0;
        typename Map<dim>::point y = x0;
        for (size_t i = 0; i < dim; i++){
            y[i] += delta[i];
        }
        for (int i = 0; i < N; i++){
            real aux = real("0");
            for (size_t j = 0; j < dim; j++){
                aux += abs(x[j]-y[j])*abs(x[j]-y[j]);
            }
            if (aux > 0){
                aux = sqrt(aux);
                logseparation.push_back(log(aux));
            }
            else{
                logseparation.push_back(std::numeric_limits<real>::quiet_NaN());
            }            
            x = map_.iterate(x);
            y = map_.iterate(y);
        }
        return logseparation;
};

// Running Lyapunov spectrum, Benettin/QR method based on Oseledets theorem
// Check (Qr decomposition): https://en.wikipedia.org/wiki/QR_decomposition
// Check (Gram-Schmidt): https://en.wikipedia.org/wiki/Gram–Schmidt_process
// Check (Oseledets thereom): https://en.wikipedia.org/wiki/Oseledets_theorem

template <size_t dim>
std::vector<std::array<real, dim>> Analyzer<dim>::lyapunovExponentConvergence(
    typename Map<dim>::point x0, int N) const{
        using point = typename Map<dim>::point;
        using matrix = typename Map<dim>::matrix;
        if (N <= 0){
            throw std::invalid_argument("Lyapunov exponent: N must be positive");
        }
        std::vector<std::array<real, dim>> running;
        running.reserve(N);

        // Tangent vectors are the COLUMNS of Q: Q[i][k] is component i of vector k.
        // Start from the identity ({} sets all the entries to zero)
        matrix Q{};
        for (size_t i = 0; i < dim; i++) Q[i][i] = real("1");
        // sum[k] accumulates log(R[k][k])
        std::array<real, dim> sum{};

        point x = x0;
        for (int n = 0; n < N; n++){
            // First step: push the tangent vectors forward: W = J(x_n) * Q
            const matrix J = map_.jacobian(x);
            matrix W{};
            for (size_t i = 0; i < dim; i++){
                for (size_t k = 0; k < dim; k++){
                    for (size_t j = 0; j < dim; j++){
                         W[i][k] += J[i][j] * Q[j][k];
                    }
                }
            }
            // Second step: QR decomposition of W by modified Gram-Schmidt, one column at a time
            for (size_t k = 0; k < dim; k++){
                // Remove from column k its components along the columns already in Q
                for (size_t j = 0; j < k; j++){
                    real projection = real("0");
                    for (size_t i = 0; i < dim; i++){
                        projection += Q[i][j] * W[i][k];
                    }
                    for (size_t i = 0; i < dim; i++){
                         W[i][k] -= projection * Q[i][j];
                    }
                }
                //The norm of what is left is R[k][k]: the stretch along direction k
                real norm = real("0");
                for (size_t i = 0; i < dim; i++) norm += W[i][k] * W[i][k];
                norm = sqrt(norm);

                // Singular Jacobian: this direction collapses and its exponent is -infinity.
                // Written as !(norm > 0) to also catch NaN, e.g. from an orbit that escaped
                if (!(norm > 0)){
                    throw std::domain_error("Lyapunov exponent: singular Jacobian or diverging orbit");
                }
                // Third step: Normalize the column and accumulate its growth
                for (size_t i = 0; i < dim; i++) Q[i][k] = W[i][k] / norm;
                sum[k] += log(norm);
            }

            //Fourth step: Store the running average and move to the next point of the orbit
            std::array<real, dim> average;
            for (size_t k = 0; k < dim; k++) average[k] = sum[k] / (n + 1);
            running.push_back(average);

            x = map_.iterate(x);
        }
        return running;
}

// Lyapunov spectrum at N: the last value of the running average
template <size_t dim>
std::array<real, dim> Analyzer<dim>::lyapunovExponent(typename Map<dim>::point x0, int N) const{
        return lyapunovExponentConvergence(x0, N).back();
}

template <size_t dim>
typename Histogram<dim>::type Analyzer<dim>::invariantMeasure(typename Map<dim>::point x0, int N, int bins) const {
    
    using point = typename Map<dim>::point;
    if (N <= 0 || bins <= 0){
        throw std::invalid_argument("Invariant measure: N and bins must be positive");
    }

    // One level of nesting per dimension, see Histogram in the header
    auto hist = Histogram<dim>::zeros(bins);
    // Each visit adds 1/N, so the histogram is already normalized
    const real weight = real("1") / N;

    const point low = map_.xmin();
    const point high = map_.xmax();

    point x = x0;
    for (int i = 0; i < N; i++) {
        // bin[j] is the bin of coordinate j: together they give the cell of the whole point
        std::array<size_t, dim> bin{};
        bool inside = true;
        for (size_t j = 0; j < dim; j++){
            // Written as !(...) to also catch NaN, e.g. from an orbit that escaped
            if (!(x[j] >= low[j] && x[j] <= high[j])){
                inside = false;
                break;
            }
            //retrieve the index of the bin of coordinate j
            //use static cast to convert to integer
            int b = static_cast<int>((x[j] - low[j]) / (high[j] - low[j]) * bins);
            // x[j] == high[j] belongs to the last bin
            if (b == bins) b--;
            bin[j] = b;
        }
        // One visit per iterate
        if (inside) cell<0>(hist, bin) += weight;
        x = map_.iterate(x);
    }
    return hist;
}
//To make sure the methods defined in this cpp are properly called from main
template class Analyzer<1>;
template class Analyzer<2>;