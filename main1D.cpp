#include <iostream>
#include <fstream>
#include <unordered_map>
#include "include/mapTemplate.h"
#include "include/ergodicAnalyzerTemplate.h"
#include "include/classicMaps1D.h"
 
int main() {

    //Initialize both the Doubling and the Logistic Map
    auto doubling = std::make_unique<DoublingMap>();

    auto logistic4 = std::make_unique<LogisticMap>(real("4.0"));
    // Alpha set tp 4.9 and sweeping between beta from -1 to 0 is chaotic
    // Fixed point at x0 = 0: simplest, Lyapunov < 0
    auto gauss_fixed   = std::make_unique <GaussIteratedMap>(real("4.9"),  real("0.0"));

    // Period 8 at x0= -0.58: periodic, Lyapunov = 0
    auto gauss_period  = std::make_unique<GaussIteratedMap>(real("4.9"), real("-0.58"));

    // Chaotic for x0= -0.5: — Lyapunov > 0
    auto gauss_chaotic = std::make_unique<GaussIteratedMap>(real("6.2"), real("-0.5"));
    
    //Create a hash map for these test maps;
    std::unordered_map<std::string, Map1D*> available1DMaps = {
        {doubling->hashKey(), doubling.get()},
        {logistic4->hashKey(), logistic4.get()} ,
        {gauss_fixed->hashKey(), gauss_fixed.get()},
        {gauss_chaotic->hashKey(), gauss_chaotic.get()},
        {gauss_period->hashKey(), gauss_period.get()}
    };

    for (const auto& [hash, map]: available1DMaps){
        std:: cout << "\nMap: " << map->name() << std::endl;
        
        //Initial condition
        // Constructed from a string so cpp_bin_float_100's own parser rounds it
        // to ~100 decimal digits, instead of inheriting a double literal's ~16
        // digit rounding (which would reproduce the double-precision collapse
        // at n~53 regardless of how much precision `real` has downstream).
        //Create the first initial orbital points from x0
        real x0("0.2");
        //Define the number of map iterations N

        int N = 500;
       
        auto entryOrbit = map->orbit({x0}, N);
        std::cout << "First "<< std::to_string(N) << " iterates from x0 = " << x0.str() << std::endl;
        for (const auto& x: entryOrbit){
            std::cout << "  " << x[0] << std::endl;
        }
    
        //Initializes the analyzer, by borrowing the map (taking its memory reference)
        Analyzer1D analyzer(*map);  // borrows, does not own   
        
        //Use the identify function as the observable function
        auto f = [](Map1D::point x) { return x[0];};
 
        auto convergence = analyzer.birkhoffConvergence({x0}, N, f);
        writeCSV(hash + "/birkhoff_convergence.csv", convergence);
        std::cout << "Birkhoff average (N=" << N << "): " << convergence.back()<<std::endl;
 
    
        auto measure = analyzer.invariantMeasure({x0}, N, 100);
        writeCSV(hash +"/invariant_measure.csv", measure);

        auto lyapConvergence = analyzer.lyapunovExponentConvergence({x0}, N);
        // In 1D the spectrum has a single exponent per step: unwrap it for the CSV
        std::vector<real> lyapValues;
        lyapValues.reserve(lyapConvergence.size());
        for (const auto& exponents: lyapConvergence) lyapValues.push_back(exponents[0]);
        writeCSV(hash + "/lyapunov_convergence.csv", lyapValues);

        // Perturb x0
        real delta = std::numeric_limits<real>::epsilon();
        auto divergence = analyzer.trajectoryDivergence({x0}, N, {delta});
        writeCSV(hash + "/trajectory_divergence.csv", divergence);

        //printout the Lyapunov exponent for the doubling map
        std::cout << "Lyapunov exponent for "<< map->name() << ": " << analyzer.lyapunovExponent({x0}, N)[0] << std::endl << std::endl;
    }
    return 0;
}