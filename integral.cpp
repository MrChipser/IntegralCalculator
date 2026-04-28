//
// Created by Bodor David on 27.04.2026.
//
#include "integral.hpp"

Function* ConstantFunction::clone() const{
    Function* newFunc = new ConstantFunction(constant);
    return newFunc;
}
double ConstantFunction::operator()(double x) const {
    return constant;
}

Function* LinearFunction::clone() const{
    Function* newFunc = new LinearFunction(constant);
    return newFunc;
}
double LinearFunction::operator()(double x) const {
    return constant*x;
}

Function* QuadraticFunction::clone() const{
    Function* newFunc = new QuadraticFunction(constant);
    return newFunc;
}
double QuadraticFunction::operator()(double x) const {
    return constant*x*x;
}

Function* CubicFunction::clone() const{
    Function* newFunc = new CubicFunction(constant);
    return newFunc;
}
double CubicFunction::operator()(double x) const {
    return constant*x*x*x;
}



SumFunction::SumFunction() {
    capacity = 2;
    functions = new const Function*[capacity];
    size = 0;
}

SumFunction::SumFunction(const Function& f, const Function& g) {
    capacity = 2;
    size = 0;
    functions = new const Function*[capacity];
    add(f); add(g);
}

SumFunction::SumFunction(const SumFunction& sumFunc) {
    capacity = sumFunc.getCapacity();
    size = sumFunc.getSize();
    functions = new const Function*[capacity];
    for (size_t i = 0; i < size; i++)
        functions[i] = sumFunc.functions[i]->clone();
}

Function* SumFunction::clone() const{
    Function* newFunc = new SumFunction(*this);
    return newFunc;
}

double SumFunction::operator()(double x) const{
    double result = 0;
    for (size_t i = 0; i < size; i++)
        result += (*functions[i])(x);
    return result;
}

void SumFunction::add(const Function& f) {
    if (size < capacity) {
        functions[size++] = f.clone();
    }
    else {
        increaseCapacity();
        functions[size++] = f.clone();
    }
}
size_t SumFunction::getCapacity() const {
    return capacity;
}
size_t SumFunction::getSize() const {
    return size;
}
SumFunction& SumFunction::operator=(const SumFunction& other) {
    if (this == &other)
        return *this;

    for (size_t i = 0; i < size; i++)
        delete functions[i];
    delete [] functions;
    capacity = other.getCapacity();
    size = other.getSize();
    functions = new const Function *[capacity];
    for (size_t i = 0; i < size; i++)
        functions[i] = other.functions[i]->clone();
    return *this;
}
void SumFunction::increaseCapacity() {
    capacity *= 2;
    const Function** newFunctions = new const Function*[capacity];
    for (size_t i = 0; i < size; ++i) {
        newFunctions[i] = functions[i];
    }
    delete[] functions;
    functions = newFunctions;
}

SumFunction::~SumFunction() {
    for (size_t i = 0; i < size; i++)
        delete functions[i];
    delete [] functions;
}

double RectangleIntegral(const Function& f, double a, double b, double dx) {
    if (dx <= 0.0) {
        throw std::invalid_argument("The distance (dx) must be bigger than 0!");
    }
    if ( a > b)
        throw std::invalid_argument("The lower limit cannot be greater than the upper limit!");
    double integralSum = 0;
    for (double x = a; x <= b; x+=dx) {
        integralSum += f(x+(dx/2))*dx;
    }
    return integralSum;
}