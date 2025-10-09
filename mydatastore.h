#ifndef MYDATASTORE_H
#define MYDATASTORE_H
#include <string>
#include <set>
#include <vector>
#include <map>
#include "datastore.h"

class MyDataStore : public DataStore {
    public:
        ~MyDataStore();

        void addProduct(Product* p);
        void addUser(User* u);
        std::vector<Product*> search(std::vector<std::string>& terms, int type);
        void dump(std::ostream& ofile);
        User* getUser(std::string usrName);


        // test function
        // void displayMap();


    private:
    std::map<std::string, Product*> product_;
    std::map<std::string, User*> user_;
    std::map<std::string, std::set<Product*>> keywordMap_;
};
#endif
