#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>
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

        virtual void display(ostream &out){
            out<<"Author:"<<authorName<<endl;
            out<<"Title:"<<bookTitle<<endl;
            out<<"Sold:"<<soldCopies<<endl;
            out<<"Price:"<<bookPrice<<endl;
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
class slabContract: public contract{

    double rate;
    public:
        slabContract(string authorName, string bookTitle, int soldCopies, double bookPrice) : contract(authorName, bookTitle, soldCopies, bookPrice){
            if( soldCopies <= 100)
                rate = 5;
            else if( soldCopies <= 500)
                rate = 8;
            else
                rate = 10;
        }
        double Royalty() override {
            return soldCopies * bookPrice * rate / 100;
        }
};

class progressiveContract: public contract{

    public:
        progressiveContract(string authorName, string bookTitle, int soldCopies, double bookPrice) : contract(authorName, bookTitle, soldCopies, bookPrice){

        }
        double Royalty() override{
            double total = 0;
            if( soldCopies > 0){
                int first = min(soldCopies, 100);
                total += first * bookPrice * 5 / 100;
            }
            
            if( soldCopies > 100)
			{
				int second = min(soldCopies - 100, 400);
            	total += second * bookPrice * 8 / 100;
            }
            if (soldCopies > 500) 
			{
            	int third = soldCopies - 500;
            	total += third * bookPrice * 10 / 100;
        	}
        	return total;
        }
};

class publisher {
private:
    contract* books[100];
    int count;

public:
    publisher() {
        count = 0;
    }

    void addBook(contract* b) {
        if (count < 100) {
            books[count] = b;
            count++;
            cout << "\nBook added successfully!\n";
        }
        else {
            cout << "Book limit reached!\n";
            delete b;
        }
    }

    void displayAll() {
        if (count == 0) {
            cout << "\nNo records available!\n";
            return;
        }

        cout << "\n===== ROYALTY STATEMENTS =====\n";

        for (int i = 0; i < count; i++) {
            cout << "\nBook " << i + 1 << endl;
            cout << "--------------------\n";
            books[i]->display(cout);
        }
    }

    double totalRoyalty() {
        double total = 0;

        for (int i = 0; i < count; i++) {
            total += books[i]->Royalty();
        }

        return total;
    }

    void saveFile() {
        ofstream file("royalty.txt");

        if (!file) {
            cout << "File opening error!\n";
            return;
        }

        file << "===== BOOK ROYALTY STATEMENTS =====\n";

        for (int i = 0; i < count; i++) {
            file << "\nBook " << i + 1 << endl;
            file << "--------------------\n";
            books[i]->display(file);
        }

        file << "\nTotal Books: " << count << endl;
        file << "Total Royalty Paid: Rs. "
             << totalRoyalty() << endl;

        file.close();

        cout << "\nData saved in royalty.txt successfully!\n";
    }

    void summary() {
        cout << "\n===== FINAL SUMMARY =====\n";
        cout << "Total Books: " << count << endl;
        cout << "Total Royalty Paid: Rs. "
             << totalRoyalty() << endl;
    }

    ~publisher() {
        for (int i = 0; i < count; i++) {
            delete books[i];
        }
    }
};


int main() {
    publisher p;
    int choice;

    do {
        cout << "\n===== BOOK ROYALTY GENERATOR =====\n";
        cout << "1. Flat Contract\n";
        cout << "2. Slab Contract\n";
        cout << "3. Progressive Contract\n";
        cout << "4. Display All Records\n";
        cout << "5. Save Records in File\n";
        cout << "6. Total Royalty Summary\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 3) {
            string authorName, bookTitle;
            int soldCopies;
            double bookPrice;

            cout << "\nEnter author name: ";
            cin >> ws;
            getline(cin, authorName);

            cout << "Enter book title: ";
            getline(cin, bookTitle);

            cout << "Enter sold copies: ";
            cin >> soldCopies;

            cout << "Enter book price: ";
            cin >> bookPrice;

            if (soldCopies < 0 || bookPrice <= 0) {
                cout << "Invalid details!\n";
                continue;
            }

            contract* b = NULL;

            if (choice == 1) {
                double rate;

                cout << "Enter royalty rate: ";
                cin >> rate;

                if (rate < 0 || rate > 100) {
                    cout << "Invalid rate!\n";
                    continue;
                }

                b = new flatContract(authorName, bookTitle, soldCopies, bookPrice, rate);
            }

            else if (choice == 2) {
              b = new slabContract(authorName, bookTitle, soldCopies, bookPrice);
            }

            else {
                b = new progressiveContract(authorName, bookTitle, soldCopies, bookPrice);
            }

            p.addBook(b);
        }

        else if (choice == 4) {
            p.displayAll();
        }

        else if (choice == 5) {
            p.saveFile();
        }

        else if (choice == 6) {
            p.summary();
        }

        else if (choice == 0) {
            p.saveFile();
            p.summary();
            cout << "\nThank you!\n";
        }

        else {
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
