#include <iostream>
#include<string>
using namespace std;

class contract{
    protected:
        string authorName;
        string bookTitle;
        int soldCopies;
        double bookPrice;

    public:
        contract(string authorName, string bookTitle, int soldCopies, double bookPrice){
            this -> authorName = authorName;
            this -> bookTitle = bookTitle;
            this -> soldCopies = soldCopies;
            this -> bookPrice = bookPrice;
        }
        
        virtual double Royalty() = 0;

        virtual display(){
            cout<<"Author:"<<authorName<<endl;
            cout<<"Title:"<<bookTitle<<endl;
            cout<<"Sold:"<<soldCopies<<endl;
            cout<<"Price:"<<bookPrice<<endl;
        }

    virtual ~contract(){

    }
};
class flatContract: public contract{
    private:
        double rate;
    
    public:
        flatContract(string authorName, string bookTitle, int soldCopies, double bookPrice, double rate): contract(authorName, bookTitle, soldCopies, bookPrice){
            this -> rate = rate;
        }
        double Royalty() override
        {
            return soldCopies * bookPrice * rate / 100;
        }
        
};


int main() {
    

    return 0;
}