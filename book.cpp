#include <sstream>
#include <iomanip>
#include "book.h"

Book::Book(const std::string name, double price, int qty,
           const std::string isbn, const std::string author):
           Product("book", name, price, qty),
           isbn_(isbn),
           author_(author)
{

}

Book::~Book()
{

}

std::set<std::string> Book::keywords() const
{
    std::set<std::string> keywords;

    // parsing through required information
    std::set<std::string> nameKeywords = parseStringToWords(name_);
    std::set<std::string> authorKeywords = parseStringToWords(author_);

    // insert parsed name keywords into the result keywords
    for(std::set<std::string>::iterator it=nameKeywords.begin(); it != nameKeywords.end(); it++) {
        keywords.insert(*it);
    }
    // insert parsed author keywords into the result keywords
    for(std::set<std::string>::iterator it=authorKeywords.begin(); it != authorKeywords.end(); it++) {
        keywords.insert(*it);
    }
    // insert parsed ISBN keywords into the result keywords
    keywords.insert(isbn_);

    return keywords;
}

std::string Book::displayString() const
{
    std::stringstream ss;

    // output the string to ss in desire format
    ss << name_ << "\n";
    ss << "Author: " << author_ << " ISBN: " << isbn_ << "\n";
    ss << std::fixed << std::setprecision(2) << price_ << " " << qty_ << " left.";

    // change ss to string
    return ss.str();
}

void Book::dump(std::ostream& os) const
{
    // output generic info of a product
    Product::dump(os);

    os << isbn_ << "\n";
    os << author_ << "\n";
}

// test for question 3
/*
int main()
{

    Book book("my's name", 99.9, 1000, "100-100-100", "Victor.sadfadsf");
    book.dump(std::cout);

    std::cout << "分割" << std::endl;

    std::cout << book.displayString() << std::endl;

    std::cout << "分割" << std::endl;

    for(auto x : book.keywords()) {
        std::cout << x << " ";
    }
    std::cout << std::endl;


    return 0;
}
*/ 
