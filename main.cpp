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

        virtual void display(){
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
        flatContract(string authorName, string bookTitle, int soldCopies, double bookPrice, double rate) : contract(authorName, bookTitle, soldCopies, bookPrice){
            this -> rate = rate;
        }
        double Royalty() override
        {
            return soldCopies * bookPrice * rate / 100;
        }
        
};


int main() {
    cout<<"Enter author name: "<<endl;
    string authorName;
    cout<<"Enter book title: "<<endl;
    string bookTitle;
    cout<<"Enter sold copies: "<<endl;
    int soldCopies;
    cout<<"Enter book price: "<<endl;
    double bookPrice;
    cout<<"Enter royalty rate: "<<endl;
    double rate;
    cin>>authorName>>bookTitle>>soldCopies>>bookPrice>>rate;
    flatContract contract(authorName, bookTitle, soldCopies, bookPrice, rate);
    contract.display();
    cout<<"Royalty: "<<contract.Royalty()<<endl;

    return 0;
}