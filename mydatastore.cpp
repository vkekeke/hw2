#include <vector>
#include <string>
#include <set>
#include <map>
#include <iomanip>

#include "mydatastore.h"
#include "util.h"

#include "book.h"
#include "clothing.h"
#include "movie.h"

MyDataStore::~MyDataStore()
{
    for(std::map<std::string, Product*>::iterator it=product_.begin(); it != product_.end(); it++) {
        delete it->second;
    }
    for(std::map<std::string, User*>::iterator it=user_.begin(); it != user_.end(); it++) {
        delete it->second;
    }
}

void MyDataStore::addProduct(Product* p)
{
    if(p != nullptr) {
        // pushback p into the database
        product_[p->getName()] = p;

        // add p into the keyword map
        std::set<std::string> pKeywords = p->keywords();
        for(std::set<std::string>::iterator it=pKeywords.begin(); it != pKeywords.end(); it++) {
            // std::cout << *it << std::endl;
            keywordMap_[*it].insert(p);  //use [] to handle both 1)key exist and 2)key not exist
        }
    }

}

void MyDataStore::addUser(User* u)
{
    if(u != nullptr) {
        user_[convToLower(u->getName())] = u;
    }
}

std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type) 
{
    std::vector<Product*> prodVector;
    std::vector<std::set<Product*>> temp;   // a vector to store all searched product sets from each term
    std::set<Product*> tempSet; // for intersection and union functions
    std::set<Product*> emptySet;    // for intersection when there no corresponding keyword match the term

    for(size_t i=0; i < terms.size(); i++) {    // search for each term and put all eligible product set to temp
        std::map<std::string, std::set<Product*>>::iterator it = keywordMap_.find(terms[i]);
        if(it != keywordMap_.end()) {   // if term is found
            temp.push_back(it->second); // add the product set to temp vector
        } else {
            temp.push_back(emptySet);   // add empty set
        }
    }

    // sort product set
    if(type) {  // OR type
        for(size_t i=0; i < temp.size(); i++) {
            tempSet = setUnion(tempSet, temp[i]);
        }
        for(std::set<Product*>::iterator it=tempSet.begin(); it != tempSet.end(); it++) {
            prodVector.push_back(*it);
        }
        
    } else {    // AND type
        tempSet = setUnion(tempSet, temp[0]);   // let tempSet have all the value of the first set of product
        for(size_t i=1; i < temp.size(); i++) {
            tempSet = setIntersection(tempSet, temp[i]);
        }
        for(std::set<Product*>::iterator it=tempSet.begin(); it != tempSet.end(); it++) {
            prodVector.push_back(*it);
        }
    }
    return prodVector;
}

void MyDataStore::dump(std::ostream& ofile) {
    // dump products
    ofile << "<products>\n";
    for(std::map<std::string, Product*>::iterator it=product_.begin(); it != product_.end(); it++) {
        (it->second)->dump(ofile);
    }
    ofile << "</products>\n";

    // dump users
    ofile << "<users>\n";
    for(std::map<std::string, User*>::iterator it=user_.begin(); it != user_.end(); it++) {
        ofile << std::fixed << std::setprecision(2);
        (it->second)->dump(ofile);
    }
    ofile << "</users>";

}

User* MyDataStore::getUser(std::string usrName)
{
    return (user_.find(usrName))->second;
}

// test code
/*
void MyDataStore::displayMap()
{
    for(std::map<std::string, std::set<Product*>>::iterator it=keywordMap_.begin(); it != keywordMap_.end(); it++) {
        std::cout << it->first << ": " << std::endl;
        for(std::set<Product*>::iterator it1=it->second.begin(); it1 != it->second.end(); it1++){
            std::cout << *it1->displayString() << std::endl;
        }
    }
}

int main()
{
    Book book("this is cool!", 99.00, 1000, "100-111-111", "Victor");
    Clothing cloth("a cool shirt", 12.00, 1001, "L", "Victor's");
    Movie movie("a cool movie", 100.00, 1002, "Cool genre", "dangerous");
    User user("Jessie", 9999.00, 1);

    MyDataStore dataStore;
    dataStore.addProduct(&book);
    dataStore.addProduct(&cloth);
    dataStore.addProduct(&movie);

    dataStore.addUser(&user);

    std::vector<std::string> terms = {"100-111-111", "genre"};
    int type = 1;

    std::vector<Product*> searchVector = dataStore.search(terms, type);

    for(size_t i=0; i < searchVector.size(); i++) {
        std::cout << searchVector[i]->displayString() << std::endl;
    }

    std::cout << "分割" << std::endl;

    dataStore.dump(std::cout);
    std::cout << std::endl;


    return 0;
}
*/