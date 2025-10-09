#include <sstream>
#include <iomanip>
#include "movie.h"

Movie::Movie(const std::string name, double price, int qty,
           const std::string genre, const std::string rating):
           Product("movie", name, price, qty),
           genre_(genre),
           rating_(rating)
{

}

Movie::~Movie()
{

}

std::set<std::string> Movie::keywords() const
{
    std::set<std::string> keywords;

    // parsing through required information
    std::set<std::string> nameKeywords = parseStringToWords(name_);
    std::set<std::string> genreKeywords = parseStringToWords(genre_);
    // insert parsed name keywords into the result keywords
    for(std::set<std::string>::iterator it=nameKeywords.begin(); it != nameKeywords.end(); it++) {
        keywords.insert(*it);
    }
    // insert parsed name keywords into the result keywords
    for(std::set<std::string>::iterator it=genreKeywords.begin(); it != genreKeywords.end(); it++) {
        keywords.insert(*it);
    }
    

    return keywords;
}

std::string Movie::displayString() const
{
    std::stringstream ss;

    // output the string to ss in desire format
    ss << name_ << "\n";
    ss << "Genre: " << genre_ << " Rating: " << rating_ << "\n";
    ss << std::fixed << std::setprecision(2) << price_ << " " << qty_ << " left.";

    // change ss to string
    return ss.str();
}

void Movie::dump(std::ostream& os) const
{
    // output generic info of a product
    Product::dump(os);

    os << genre_ << "\n"; 
    os << rating_ << "\n";
}

// test
/*
int main()
{

    Movie movie("my's name", 99.9, 1000, "DRRRRRama", "RRRATE");
    movie.dump(std::cout);
    movie.dump(std::cout);

    std::cout << "分割" << std::endl;

    std::cout << movie.displayString() << std::endl;

    std::cout << "分割" << std::endl;

    for(auto x : movie.keywords()) {
        std::cout << x << " ";
    }
    std::cout << std::endl;


    return 0;
}
*/