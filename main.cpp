#include "product.h"
#include <QCoreApplication>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <string>

bool addProduct(std::map<int,Product>& inv, int code, std::string name, int quantity){
    std::map<int,Product>::const_iterator it = inv.find(code);
    if(it!=inv.end()){
        return false;
    }
    if(quantity < 0){
        inv.emplace(code,Product{name,0});
        return true;
    }else{
        inv.emplace(code,Product{name,quantity});
        return true;
    }
}

void showInventory(const std::map<int,Product>& inv){
    std::cout << "\n========== INVENTORY ==========\n";
    for(auto it = inv.begin(); it != inv.end(); ++it){
        std::cout << "Code     : " << it->first << "\n";
        std::cout << "Name     : " << it->second.name << "\n";
        std::cout << "Quantity : " << it->second.quantity << "\n";
        std::cout << "-------------------------------\n";
    }
}

void findProductByCode(const std::map<int,Product>& inv, int code){
    auto it = inv.find(code);
    if(it!=inv.end()){
        std::cout << "\n========== PRODUCT ==========\n";
        std::cout << "Code     : " << it->first << "\n";
        std::cout << "Name     : " << it->second.name << "\n";
        std::cout << "Quantity : " << it->second.quantity << "\n";
        std::cout << "=============================\n";
    }
}

void updateQuantity(std::map<int,Product>& inv, int code, int quan){
    auto it = inv.find(code);
    if(it != inv.end()){
        int newQuantity = it->second.quantity + quan;
        if(newQuantity < 0 ){
            it->second.quantity = 0;
            std::cerr << "Quantity Was Less Than 0, Changed To 0\n";
        }else{
            it->second.quantity = newQuantity;
        }
    }
}

unsigned char to_lower_char(unsigned char c){
    return std::tolower(c);
}

std::string to_lower(const std::string& s){
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), to_lower_char);
    return out;
}

void findProductByName(const std::map<int,Product>& inv, std::string name){
    name = to_lower(name);
    bool found = false;
    for(auto it = inv.begin(); it != inv.end(); ++it){
        std::string prodName = to_lower(it->second.name);
        if(prodName.find(name) != std::string::npos){
            if(!found) std::cout << "\n========== SEARCH RESULTS ==========\n";
            found = true;
            std::cout << "Code     : " << it->first << "\n";
            std::cout << "Name     : " << it->second.name << "\n";
            std::cout << "Quantity : " << it->second.quantity << "\n";
            std::cout << "-----------------------------------\n";
        }
    }
    if(!found){
        std::cout << "\nNo product found with name containing \"" << name << "\"\n";
    }
}

bool codeExists(std::map<int,Product>& inv, int code){
    auto it = inv.find(code);
    if(it!=inv.end()){
        std::cerr<< "Code Already Exists\n";
        return true;
    }else{
        return false;
    }
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int tmpC;
    std::string tmpN;
    int tmpQ;

    std::map<int,Product> inv;

    inv.emplace(1,Product{"leches",6});
    inv.emplace(2,Product{"agua",8});
    inv.emplace(3,Product{"galletas",10});
    inv.emplace(4,Product{"sillas",15});
    inv.emplace(5,Product{"mesas",5});

    int opt = 0;

    std::cout << "\n---Vic's Grocery Store---\n" << std::endl;
    do{
        std::cout << "[1] Add A New Product\n";
        std::cout << "[2] Show Inventory\n";
        std::cout << "[3] Find Product By Name\n";
        std::cout << "[4] Find Product By Code\n";
        std::cout << "[5] Sum Quantity Of A Product\n";
        std::cout << "[6] Exit\n";
        std::cout << "Choose : ";

        std::cin >> opt ;

        if(opt == 1){
            int tmpC;
            std::string tmpN;
            int tmpQ;

            std::cout << "\nChoose A Code     : ";
            std::cin >> tmpC;
            if(!codeExists(inv,tmpC)){
                std::cout << "Choose A Name     : ";
                std::cin >> tmpN;
                std::cout << "Choose A Quantity : ";
                std::cin >> tmpQ;
                if(addProduct(inv,tmpC,tmpN,tmpQ)){
                    std::cout << "The Product Was Added Correctly\n";
                }else{
                    std::cerr << "We Had A Problem Adding Your Code\n";
                }
            }
        }else if(opt == 2){
            showInventory(inv);
        }else if(opt == 3){
            std::cout << "\nChoose A Name : ";
            std::cin >> tmpN;
            findProductByName(inv,tmpN);
        }else if(opt == 4){
            std::cout << "\nChoose A Code : ";
            std::cin >> tmpC;
            findProductByCode(inv,tmpC);
        }else if(opt == 5){
            std::cout << "\nChoose A Code     : ";
            std::cin >> tmpC;
            std::cout << "Choose A Quantity : ";
            std::cin >> tmpQ;
            updateQuantity(inv,tmpC,tmpQ);
        }else if(opt != 6){
            std::cerr << "Choose A Valid Option\n";
        }
    }while(opt!=6);

    return 0;
}
