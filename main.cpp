/************************************************************/
/* Author: Keith Groves */
/* Major: Computer Science */
/* Creation Date: 11/2/2025 */
/* Due Date: November 11, 2025 */
/* Course: CSC237 010 */
/* Professor Name: Dr. Taqueer Hussain */
/* Assignment: Project #2 */
/* Filename: main.cpp */
/* Purpose: This is a program that processes stock information 
/* from a text file and outputs the total number of transactions, a stock portfolio, and an adivisory table. */
/************************************************************/

#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <fstream>
#include "Transactions.h"

using namespace std;
// function prototypes
void FileReader(ifstream& file);
void TransactionsReader(ifstream& file, vector<Transactions>& list);
void PortfolioReader(vector<Transactions> list);
void AdvisoryReader(vector<Transactions> list);
void TransactionsOutput(vector<Transactions> list);
void PortfolioOutput(vector<string> name, vector<int> share, vector<double> total_price, vector<double> average_price);
void AdvisoryOutput(vector<Transactions> list);
void TransactionsTracker(vector<Transactions>& list);

int main()
{
    vector<Transactions> Entries; // Vector storing stock entries
    ifstream fp; // Transactions file
    FileReader(fp);
    TransactionsReader(fp, Entries);
    PortfolioReader(Entries);
    AdvisoryReader(Entries);
}

  /*****************************************************************/
  /*    Function name:   FileReader                                */
  /*    Description:     Attempts to open a file. If the           */
  /*                     file fails to open then an error message  */
  /*                     is displayed     	                       */
  /*    Parameters (In): ifstream file - the file to be oppened.   */
  /*    Return Value:    none                                      */
  /*****************************************************************/ 
void FileReader(ifstream& file)
{
    string input = " ";
    cout << "please enter the file name" << endl;
    cin >> input;
    file.open(input);
    if(!file) // outputs an error if the file fails to open.
    {
        cout << "invalid file." << endl;
        exit(1);
    }
}

  /*****************************************************************/
  /*    Function name:   TransactionsReader                        */
  /*    Description:     Attempts to read a text file with stock   */
  /*                     entries into a vector array of            */
  /*                     Transaction objects. fails if an entry    */
  /*                     contains invalid inputs.     	           */
  /*    Parameters (In): ifstream& file - the file being read.      */
  /*                     vector<Transactions>& list - a vector     */
  /*                     that stores stock entries                 */
  /*    Return Value:    none                                      */
  /*****************************************************************/ 
void TransactionsReader(ifstream& file, vector<Transactions>& list)
{
    string header; // stores the file header
    int line = 0; // stores the transaction line

    // temporarily stores transaction information
    int date;
    string stock;
    char type;
    int shares;
    double price;

    getline(file, header); 
    while (!(file >> date) == false)// executes the loop as long as the date is valid 
    {
        line++;
        /* if a stock entry has an invalid input, the type of error and transaction number will be outputed
        before closing the program.*/
        if (!(file >> stock))
        {
            cout << "Invalid transaction stock: Transaction " << line << endl;
            exit(1);
        }
        /*A special fail case will occur if the transaction type isn't buy or sell*/
        if (!(file >> type) || type != 'S' && type != 'B' && type != 'b' && type != 's')
        {
            cout << "Invalid transaction type: Transaction " << line << endl;
            exit(1);
        }
        if (!(file >> shares))
        {
            cout << "Invalid transaction shares: Transaction " << line << endl;
            exit(1);
        }
        if (!(file >> price))
        {
            cout << "Invalid transaction price: Transaction " << line << endl;
            exit(1);
        }
        Transactions temp(date, stock, type, shares, price); // temporarilly passes stock information into a transactions object
        list.push_back(temp); // pushes temp to the back of the main vector array.
    }

    if (file.eof()) // outputs every stock entry if the end of the file is successuly reached
    {
        TransactionsOutput(list);
    }
    else /* if the loop terminates before reaching the end of the file, an error has occured 
         and the program must be termintated.*/
    {
        line++;
        cout << "Invalid transaction date: Transaction " << line << endl;
        exit(1);
    }
}

  /*****************************************************************/
  /*    Function name:   PortfolioReader                           */
  /*    Description:     goes through a list of stock entries and  */
  /*                     creates a portfolio that has the total    */
  /*                     number of shares, the total price paid,   */
  /*                     and the average price paid for each stock.*/
  /*    Parameters (In): vector<Transactions>& list - a vector     */
  /*                     that stores stock entries                 */
  /*    Return Value:    none                                      */
  /*****************************************************************/ 
void PortfolioReader(vector<Transactions> list)
{
    bool unique; // a boolean to check if a transaction has the same stock name as a previous transaction
    vector<string> name; // a vector to store stock names
    vector<int> share; // a vector to store stock shares
    vector<double> total_price; // a vector to store the total prices of stocks
    vector<double> average_price; // a vector to store the average prices of stocks
    TransactionsTracker(list); // ensure every stock (that should be sold) has been properly sold.
    for (int i = 0; i < list.size(); i++) // go through each transaction entry
    {
        unique = true;
        for (int j = 0; j < name.size(); j++) // go through each stock currently in the porftfolio
        {
            if (name[j] == list[i].Get_Stock()) /*If the stock name of the transaction is the same as any in the portfolio, then
                                                 the transaction is not unique*/
            {
                unique = false;
                total_price[j] = total_price[j] + (list[i].Get_Price() * list[i].Get_Share()); /*Add the product of the current price and 
                                                                                               shares to the total price of the portfolio item*/
                share[j] = share[j] + list[i].Get_Share();  /*Add the current shares to the total shares of the portfolio item*/
            }
        }

        if (unique) /*if the stock hasn't appeared previously in the array, add its name, shares, and total price to the portfolio*/ 
        {
            name.push_back(list[i].Get_Stock());   
            total_price.push_back(list[i].Get_Price() * list[i].Get_Share());
            share.push_back(list[i].Get_Share());   
        }
    }
    for (int i = 0; i < name.size(); i++) 
    {
        average_price.push_back(total_price[i]/share[i]); // divide the portfolio item's total price and shares to get its average price.
    }
    PortfolioOutput(name, share, total_price, average_price);
}  

  /*****************************************************************/
  /*    Function name:   AdvisoryReader                            */
  /*    Description:     goes through a list of stock entries and  */
  /*                     creates a Advisory table that has the     */
  /*                     transaction date, the price paid per      */
  /*                     share, and the remaining shares for the   */
  /*                     most recent purchases.                    */
  /*    Parameters (In): vector<Transactions>& list - a vector     */
  /*                     that stores stock entries                 */
  /*    Return Value:    none                                      */
  /*****************************************************************/ 
void AdvisoryReader(vector<Transactions> list)
{
    TransactionsTracker(list); // ensure every stock (that should be sold) has been properly sold.
    for (int i = list.size() - 1; i > 0; i--) //go through every transaction, starting at the back.
    {
        string cur = list[i].Get_Stock(); // stores the current stock name
        int j = i; // stores the current entry's position
        while (j > 0)
        {
            if (list[j - 1].Get_Stock() == cur) // gets rid of every previous transaction in the array with the same name as the current stock.
            {
                list.erase(list.begin() + (j - 1));
            }
            j--;
        }
    }
    AdvisoryOutput(list);
}

  /*****************************************************************/
  /*    Function name:   TransactionsTracker                       */
  /*    Description:     goes through a list of stock entries and  */
  /*                     sells shares (if the the entry was sold)  */
  /*                     from the most recent previous entry.      */
  /*                     removes the entries after they have been  */
  /*                     completely sold.                          */
  /*    Parameters (In): vector<Transactions>& list - a vector     */
  /*                     that stores stock entries                 */
  /*    Return Value:    none                                      */
  /*****************************************************************/ 
void TransactionsTracker(vector<Transactions>& list)
{
    for (int i = 0; i < list.size(); i++) // go through each transaction entry
    {
        int NewShares = 0; //stores the remaing shares of an entry after being potentially sold.
        int Soldshares = list[i].Get_Share(); // stores the number of shares for the current transaction
        int j = i; // stores the index of the current entry
        if (list[i].Get_Type() == 'S') // is the current transaction type a sell?
        {
            while (j > 0 && Soldshares > 0) /* evaluates every previous entry as long as there are unsold shares left and 
                                            the front of the array hasn't been reached. */
            {
                if (list[j - 1].Get_Stock() == list[i].Get_Stock()) /* is the current entry's stock name the same as the 
                                                                    previous entry's stock name?*/
                {
                    if (Soldshares < list[j - 1].Get_Share()) /* are the sold shares less than the previous shares? */
                    {
                        NewShares = list[j - 1].Get_Share() - Soldshares; // the remaining shares of the previous entry is the difference between its shares and the sold shares.
                        list[j - 1].Set_Share(NewShares); // update the previous entry's shares with the remaing shares.
                        Soldshares = 0; // update the sold shares to 0.
                    }
                    else if(Soldshares >= list[j - 1].Get_Share()) /* are the sold shares greater than or equal to the previous shares? */
                    {
                        Soldshares = Soldshares - list[j - 1].Get_Share(); // the remaining shares that need to be sold is the difference between the its shares and the previous shares
                        list[j - 1].Set_Share(0); // update the previous entry's shares to 0;
                    }

                }
                j--;
            }
            list.erase(list.begin() + i); //erase the entry after its shares are sold.
        }
    }
    for (int i = list.size() - 1; i > 0; i--) //erase extra entries with no remaining shares
    {
        if (list[i].Get_Share() == 0)
        {
            list.erase(list.begin() + i);
        }
    } 
}

  /*****************************************************************/
  /*    Function name:   AdvisoryOutput                            */
  /*    Description:     displays the most recent transactions in  */
  /*                     the given vector.                         */
  /*    Parameters (In): vector<Transactions> v - the vector being */
  /*                     displayed.                                */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void AdvisoryOutput(vector<Transactions> list)
{
    cout << fixed << setprecision(2);
    cout << endl;
    cout << "Advisory Table (Latest Unsold Stock):" << endl;
    cout << left;
    cout << setw(7) << "Stock" << " ";
    cout << setw(9) << "Date" << " ";
    cout << setw(15) << "#Unsold Shares" << " ";
    cout << setw(5) << "Share Price($)" << " ";
    cout << endl;
    cout << right;
    cout << setfill('-');
    cout << setw(53) << " " << endl;
    cout << setfill(' ');
    cout << left; 
    for (int i = 0; i < list.size(); i++)
    {
        cout << setw(6) << list[i].Get_Stock() << " "; 
        cout << setw(15) << list[i].Get_Date() << " ";
        cout << setw(12) << list[i].Get_Share() << " "; 
        cout << list[i].Get_Price();
        cout << endl;
    }
    cout << endl;  
}

  /*****************************************************************/
  /*    Function name:   PortfolioOutput                           */
  /*    Description:     displays the average price, total price,  */
  /*                     number of shares, and stock names for each*/ 
  /*                     stock                                     */ 
  /*    Parameters (In): vector<string> name - stores stock names  */
  /*                     vector<int> share - stores total shares   */
  /*                     vector<double> total_price - stores total */
  /*                     prices                                    */
  /*                     vector<double> - stores average prices    */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void PortfolioOutput(vector<string> name, vector<int> share, vector<double> total_price, vector<double> average_price)
{
    cout << fixed << setprecision(2);
    cout << endl;
    cout << "Portfolio:" << endl;
    cout << left;
    cout << setw(7) << "Stock" << " ";
    cout << setw(9) << "#Shares" << " ";
    cout << setw(15) << "Price Paid($)" << " ";
    cout << setw(5) << "Avg Price($)" << " ";
    cout << endl;
    cout << right;
    cout << setfill('-');
    cout << setw(53) << " " << endl;
    cout << setfill(' ');
    cout << left;  
    for (int i = 0; i < name.size(); i++)
    {
        cout << setw(8) << name[i] << " "; 
        cout << setw(10) << share[i] << " ";
        cout << setw(16) << total_price[i] << " "; 
        cout << average_price[i];
        cout << endl;
    }
    cout << endl;
}

  /*****************************************************************/
  /*    Function name:   TransactionsOutput                        */
  /*    Description:     displays the transactions in the given    */
  /*                     vector.                                   */
  /*    Parameters (In): vector<Transactions> v - the vector being */
  /*                     displayed.                                */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void TransactionsOutput(vector<Transactions> list)
{
    cout << fixed << setprecision(2);
    cout << endl;
    cout << "All Transactions:" << endl;
    cout << left;
    cout << setw(10) << "Date" << " " << "Stock" << setw(3) << " " << "Type" << setw(3) << " " << "#Shares" << setw(3) <<  " " << "Share Price($)" << endl;
    cout << right;
    cout << setfill('-');
    cout << setw(53) << " " << endl;
    cout << setfill(' ');
    cout << left;
    for (int i = 0; i < list.size(); i++)
    {
        cout << setw(10) << list[i].Get_Date() << " "; 
        cout << setw(7) << list[i].Get_Stock() << " ";
        cout << setw(6) << list[i].Get_Type() << " "; 
        cout << setw(9) << list[i].Get_Share() << " ";
        cout << list[i].Get_Price();
        cout << endl;
    }
    cout << endl;
}