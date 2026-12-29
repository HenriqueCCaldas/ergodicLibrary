#pragma once
#include "mapTemplate.h"
#include <stdexcept>
#include <fstream>
#include <filesystem>



class DoublingMap : public Map1D{
public:
    explicit DoublingMap() : Map1D("doublingMap", {}) {}
    //For y 
    point iterate(point x) const override {
        return {fmod(2.0 * x[0], 1.0)}; 
    }
    matrix jacobian(point /*x*/) const override { 
        return {2.0}; 
    }
    std::string name() const override { 
        return "Doubling Map";
    }
    point xmin() const override { 
        return {0.0};
    }
    point xmax()  const override { 
        return {1.0}; 
    }
};

// Logistic map: T(x) = r * x * (1 - x), x in [0,1]

class LogisticMap : public Map1D {
private:
    //alias of the parameter in the base class Map 
    real& r_;
public:
    explicit LogisticMap(real r);
    point iterate(point x) const override{
        return {(r_ * x[0] * (1 - x[0]))};
    }
    matrix jacobian (point x) const override {
        return {r_ * (1 - 2 * x[0])};
    }
    std::string name() const override {
        return ("Logistic Map at " + r_.str());
    }
    point xmin() const override {
        return {0.0};
    }
    point xmax() const override {
        return {1.0}; 
    }
};


class GaussIteratedMap: public Map1D{
private:
    //alias the parameters from the base class Map
    real& alpha_;
    real& beta_;
public:
    explicit GaussIteratedMap(real alpha, real beta)
    : Map1D("gaussIterated", {alpha, beta}), 
    alpha_(params()[0]), 
    beta_(params()[1]) {};
    
    point iterate(point x) const override {
        return {exp(-alpha_ * x[0] * x[0]) + beta_};
    }
    matrix jacobian(point x) const override {
        return {-2.0 * alpha_ * x[0] * exp(-alpha_ * x[0] * x[0])};
    }
    std::string name () const override {
        return "Gauss Iterated Map at (" + alpha_.str() + "," + beta_.str() + ')';
    }
    point xmin() const override {
        return {-1.0};
    }
    point xmax() const override {
        return {1.0}; 
    }  
};

void writeCSV(const std::string&, const std::vector<real>&);

