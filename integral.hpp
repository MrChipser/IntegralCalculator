#include <cstdio>
#include "memtrace.h"
#include <stdexcept>
class Function {
public:
    /**
     * @brief the value of the function at x
     * @param x input variable
     * @return f(x)
     */
    virtual double operator()(double x) const = 0;
    /**
     * @brief virtual destructor
     */
    virtual ~Function() {}
    /**
     * @brief virtual clone function for deep copies later for sumFunction
     * @return pointer to a dynamically allocated memory address into which the original function was copied
     */
    virtual Function* clone() const = 0;
};
/**
 * @brief constant function : f(x) = c
 */
class ConstantFunction : public Function{
    double constant;
public:
    /**
     * @brief Constructor for setting the constant multiplier
     * @param a the constant
     */
    ConstantFunction(double a) : constant(a) {}
    Function* clone() const;
    double operator()(double x) const;
};
/**
 * @brief linear function : f(x) = c*x
 */
class LinearFunction : public Function{
    double constant;
public:
    LinearFunction(double a) : constant(a) {}
    Function* clone() const;
    double operator()(double x) const;
};
/**
 * @brief quadratic function : f(x) = c*x^2
 */
class QuadraticFunction : public Function{
    double constant;
public:
    QuadraticFunction(double a) : constant(a) {}
    Function* clone() const;
    double operator()(double x) const;
};
/**
 * @brief cubic function : f(x) = c*x^3
 */
class CubicFunction : public Function{
    double constant;
public:
    CubicFunction(double a) : constant(a) {}
    Function* clone() const;
    double operator()(double x) const;
};
/**
 * @brief sum of other functions using heterogen collection (functions)
 */
class SumFunction : public Function {
    const Function** functions;
    size_t size = 0;
    size_t capacity = 2;
    /**
     * @brief doubles the storing capacity
     */
    void increaseCapacity();
public:
    /**
     * @brief returns a sumFunction with capacity = 2
     */
    SumFunction();
    /**
     * @brief return a sumFunction with f and g in it, capacity = 2
     */
    SumFunction(const Function& f, const Function& g);
    SumFunction(const SumFunction& sumFunc);
    Function* clone() const;
    double operator()(double x) const;
    /**
     * @brief adds another function to the sum
     * @param f constant reference of the function
     */
    void add(const Function& f);
    size_t getCapacity() const;
    size_t getSize() const;
    SumFunction& operator=(const SumFunction& other);
    ~SumFunction();
};

/**
     * @brief calculates the integral of f in the [a,b] interval with a precision of dx
     * @param f the function it's integrating
     * @param a lower limit of the integration
     * @param b upper limit of the ingeration
     * @param dx size of the rectangles used in the integration method - smaller dx -> more precise result
     * @return the result of the integral
     * @throw invalid_argument if a > b or dx <= 0
     */
double RectangleIntegral(const Function& f, double a, double b, double dx);

