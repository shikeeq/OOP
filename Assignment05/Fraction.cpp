#include"Fraction.h"
// Reduce the fraction
void Fraction::reduce(){
    int gcd_val=1;
    gcd_val =gcd(numerator,denominator);
    numerator/=gcd_val;
    denominator/=gcd_val;
}

// Add overloading
Fraction Fraction::operator+(Fraction& fraction){
    int numerator=this->numerator*fraction.denominator+this->denominator*fraction.numerator;
    int denominator=this->denominator*fraction.denominator;
    Fraction f(numerator,denominator);
    f.reduce();
    return f;
}
// Sub overloading
Fraction Fraction::operator-(Fraction& fraction){
    int numerator=this->numerator*fraction.denominator-this->denominator*fraction.numerator;
    int denominator=this->denominator*fraction.denominator;
    Fraction f(numerator,denominator);
    f.reduce();
    return f;
}
// Multiply overloading
Fraction Fraction::operator*(Fraction fraction){
    int numerator=this->numerator*fraction.numerator;
    int denominator=this->denominator*fraction.denominator;
    Fraction f(numerator,denominator);
    f.reduce();
    return f;
}
// Divide overloading
Fraction Fraction::operator/(Fraction fraction){
    int numerator=this->numerator*fraction.denominator;
    int denominator=this->denominator*fraction.numerator;
    Fraction f(numerator,denominator);
    f.reduce();
    return f;
}
// Less than
bool Fraction::operator<(Fraction fraction){
    return (this->numerator*fraction.denominator)<(this->denominator*fraction.numerator);
}

// Less than and equal
bool Fraction::operator<=(Fraction fraction){
    return (this->numerator*fraction.denominator)<=(this->denominator*fraction.numerator);
}

// Equal
bool Fraction::operator==(Fraction fraction){
    return (this->numerator*fraction.denominator)==(this->denominator*fraction.numerator);
}

// Not equal
bool Fraction::operator!=(Fraction fraction){
    return (this->numerator*fraction.denominator)!=(this->denominator*fraction.numerator);
}

// Greater than
bool Fraction::operator>(Fraction fraction){
    return (this->numerator*fraction.denominator)>(this->denominator*fraction.numerator);
}

// Greater than and equal
bool Fraction::operator>=(Fraction fraction){
    return (this->numerator*fraction.denominator)>=(this->denominator*fraction.numerator);
}

// Typecast to double
double Fraction::shift_to_double(){
   return static_cast<double>(numerator)/denominator;
}

// Typecast to string
string Fraction::shift_to_string(){
    return to_string(numerator)+"/"+to_string(denominator);
}
// Inserter for streams
ostream& operator<<(ostream& os,Fraction& fraction){
    if(fraction.numerator==0){// deal with zero
        os<<0;
        return os;
    }
    else if(fraction.denominator==1){// deal with integer
        os<<fraction.numerator;
        return os;
    }
    if(fraction.numerator*fraction.denominator<0){
        fraction.numerator=abs(fraction.numerator)*-1;
        fraction.denominator=abs(fraction.denominator);
    }
    else{
    os<<fraction.numerator<<"/"<<fraction.denominator;// normal fraction
    return os;
    }
}

// Extractor for streams
istream& operator>>(istream& is, Fraction& fraction) {
    string ch;
    is >> ch;
    size_t index = ch.find('/');
    if (index != string::npos) {// normal fraction
        fraction.numerator = stoi(ch.substr(0, index));
        fraction.denominator = stoi(ch.substr(index + 1));
    } else {// deal with integer
        fraction.numerator = stoi(ch);
        fraction.denominator = 1;
    }      
    return is;
}

//  Conversion from a finite decimal string
Fraction Fraction::convert_to_fraction(string decimal){
    int integer_part,decimal_part;
    int i;
    for(i=0;i<decimal.length();i++){
        if(decimal[i]=='.'){
            integer_part=stoi(decimal.substr(0,i));
            decimal_part=stoi(decimal.substr(i+1,decimal.length()-1-i));
            break;
        }
    }
    int denominator=pow(10,decimal.length()-1-i);
    int numerator=integer_part*denominator+decimal_part;
    Fraction f1(numerator,denominator);
    f1.reduce();
    return f1;
}

int main(){
    Fraction f1;// Default Constructor
    Fraction f2(3,4),f3(2,3);// Constructor takes two integers as parameters
    Fraction f4=f3;// Copy Constructor 
    cout<<"Default Constructor:"<< f1<<endl;
    cout<<"Constructor takes two integers as parameters:"<< f2<<endl;
    cout<<"Copy Constructor:"<< f4<<endl;
    
    string s=f2.shift_to_string();// Typecast to string
    cout<<"Typecast to string:"<<s<<endl;
    
    double d=f2.shift_to_double();// Typecast to double
    cout<<"Typecast to double:"<<d<<endl;
    
    // Conversion from a finite decimal string to fraction
    cout<<"Please enter a decimal string:"<<endl;
    double decimal;
    cin >> decimal;
    f1=f1.convert_to_fraction(to_string(decimal));
    cout<<"Conversion from a finite decimal string to fraction is:"<<f1<<endl;

    // Arithmetic and Logical operations
    Fraction f5,f6;
    string op;
    while(1){// Loop for arithmetic and logical operations
    cout<<"Please enter the first fraction:"<<endl;
    cin>> f5;
    cout<<"Please enter the second fraction:"<<endl;
    cin>> f6;
    cout << "Please enter a operation (logical or arithmetical):"<<endl;
    cin >> op;
    string result;
    // Detects the type of operation and outputs the operation formula and result
    if(op == "+"){
        f1=f5+f6;
        cout<<f5<<" + "<<f6<<" = "<<f1<<endl;
    }
    else if(op == "-"){
        f1=f5-f6;
        cout<<f5<<" - "<<f6<<" = "<<f1<<endl;
    }
    else if(op == "*"){
        f1=f5*f6;
        cout<<f5<<" * "<<f6<<" = "<<f1<<endl;
    }
    else if(op == "/"){
        f1=f5/f6;
        cout<<f5<<" / "<<f6<<" = "<<f1<<endl;
    }
    else if(op == "<"){
        result=f5<f6?"true":"false";
        cout<<f5<<" < "<<f6<<" = "<<result<<endl;
    }
    else if(op == "<="){
        result=f5<=f6?"true":"false";
        cout<<f5<<" <= "<<f6<<" = "<<result<<endl;
    }
    else if(op == "==" or op == "="){
        result=f5==f6?"true":"false";
        cout<<f5<<" == "<<f6<<" is "<<result<<endl;
    }
    else if(op == "!="){
        result=f5!=f6?"true":"false";
        cout<<f5<<" != "<<f6<<" is "<<result<<endl;
    }
    else if(op == ">"){
        result=f5>f6?"true":"false";
        cout<<f5<<" > "<<f6<<" is "<<result<<endl;
    }
    else if(op == ">="){
        result=f5>=f6?"true":"false";
        cout<<f5<<" >= "<<f6<<" is "<<result<<endl;
    }
    else{
        cout<<"Invalid operation"<<endl;
    }
    cout<<"continue?(y/n)"<<endl;// continue to test or not
    cin>>op;
    if(op=="n"){// stop
        break;
    }
    }
    return 0;
}
