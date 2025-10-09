#include <sstream>
#include <iomanip>
#include "clothing.h"

Clothing::Clothing(const std::string name, double price, int qty,
           const std::string size, const std::string brand):
           Product("clothing", name, price, qty),
           size_(size),
           brand_(brand)
{

}

Clothing::~Clothing()
{

}

std::set<std::string> Clothing::keywords() const
{
    std::set<std::string> keywords;

    // parsing through required information
    std::set<std::string> nameKeywords = parseStringToWords(name_);
    std::set<std::string> brandKeywords = parseStringToWords(brand_);

    // insert parsed name keywords into the result keywords
    for(std::set<std::string>::iterator it=nameKeywords.begin(); it != nameKeywords.end(); it++) {
        keywords.insert(*it);
    }
    // insert parsed brand keywords into the result keywords
    for(std::set<std::string>::iterator it=brandKeywords.begin(); it != brandKeywords.end(); it++) {
        keywords.insert(*it);
    }

    return keywords;
}

std::string Clothing::displayString() const
{
    std::stringstream ss;

    // output the string to ss in desire format
    ss << name_ << "\n";
    ss << "Size: " << size_ << " Brand: " << brand_ << "\n";
    ss << std::fixed << std::setprecision(2) << price_ << " " << qty_ << " left.";

    // change ss to string
    return ss.str();
}

void Clothing::dump(std::ostream& os) const
{
    // output generic info of a product
    Product::dump(os);

    os << size_ << "\n"; 
    os << brand_ << "\n";
}


// test
/*
int main()
{

    Clothing cloth("my's name", 99.9, 1000, "LLarge", "Victor.sadfadsf");
    cloth.dump(std::cout);
    cloth.dump(std::cout);

    std::cout << "分割" << std::endl;

    std::cout << cloth.displayString() << std::endl;

    std::cout << "分割" << std::endl;

    for(auto x : cloth.keywords()) {
        std::cout << x << " ";
    }
    std::cout << std::endl;


    return 0;
}
*/