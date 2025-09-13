#ifndef FRACTION_H
#define FRACTION_H
#include<iostream>
#include<string>
#include<numeric>
#include<cmath>
using namespace std;

struct Fraction
{
public:
    int numerator;
    int denominator;
    //Default Constructor
    Fraction(){numerator=0;denominator=1;};

    // Constructor takes two integers as parameters
    Fraction(int numerator, int denominator)
    {
        this->numerator=numerator;
        this->denominator=denominator;
    }

    // Copy Constructor
    Fraction(const Fraction& fraction)
    {
        numerator=fraction.numerator;
        denominator=fraction.denominator;  
    }

    // Reduce the fraction
    void reduce();

    // Add overloading
    Fraction operator+(Fraction& fraction);

    // Sub overloading
    Fraction operator-(Fraction& fraction);

    // Multiply overloading
    Fraction operator*(Fraction fraction);

    // Divide overloading
    Fraction operator/(Fraction fraction);

    // Less than
    bool operator<(Fraction fraction);

    // Less than and equal
    bool operator<=(Fraction fraction);

    // Equal
    bool operator==(Fraction fraction);

    // Not equal
    bool operator!=(Fraction fraction);

    // Greater than
    bool operator>(Fraction fraction);

    // Greater than and equal
    bool operator>=(Fraction fraction);

    // Typecast to double
    double shift_to_double();

    // Typecast to string
    string shift_to_string();

    // Inserter for streams
    friend ostream& operator<<(ostream& os,Fraction& fraction);

    // Extractor for streams
    friend istream& operator>>(istream& is, Fraction& fraction);
    
    //  Conversion from a finite decimal string
    Fraction convert_to_fraction(string decimal);

};
#endif