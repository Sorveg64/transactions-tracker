/************************************************************/
/* Author: Keith Groves */
/* Major: Computer Science */
/* Creation Date: 11/2/2025 */
/* Due Date: November 11, 2025 */
/* Course: CSC237 010 */
/* Professor Name: Dr. Taqueer Hussain */
/* Assignment: Project #2 */
/* Filename: Transactions.h */
/* Purpose: Declares a class called Transactions.h that holds member functions and variables.
Transactions.h holds 2 ints, 1 char, 1 string, and 1 double. the integer variables represent the date and number
of shares found in the entry for a stock transaction. the double variable represents the price of a transaction.
The char represents the transaction type (buy or sell). The string variable represents the name of a stock. each member variable can be
accessed or changed by mutator and accessor functions.*/
/************************************************************/

#include <iostream>
#include <iomanip>

using namespace std;


class Transactions
{
    private:

    int date; // Object's transaction date
    string stock; // Object's stock name
    char type; // Object's transaction type
    int shares; // Object's shares amount
    double price; // Object's transaction price

    public:
  /*****************************************************************/
  /*    Function name:   Transactions                               */
  /*    Description:     Will construct a Transactions object.*/
  /*                     Default values are 2 empty ints, 1 string,*/
  /*                     1 char, and 1 double		  			   */
  /*    Parameters (In): string st - the stock name to be placed in an object  */
  /*                     int dt - the date to be placed in an object */
  /*                     int shr - the number of shares to be placed in an object */
  /*                     char tp - the transaction type to be placed in an object */
  /*                     double prc - the transaction price to be placed in an object    */
  /*    Return Value:    none                                      */
  /*****************************************************************/  
    Transactions(int dt = 0, string st = " ", char tp = ' ', int shr = 0, double prc = 0);
  //GETTERS
  /*****************************************************************/
  /*    Function name:   Get_Date                                   */
  /*    Description:     Will retrieve the object's date.        */
  /*    Parameters:      none                                      */
  /*    Return Value:    int                                    */
  /*****************************************************************/
    int Get_Date() const;
  /*****************************************************************/
  /*    Function name:   Get_Stock                                   */
  /*    Description:     Will retrieve the object's stock name.     */
  /*    Parameters:      none                                      */
  /*    Return Value:    string                                    */
  /*****************************************************************/
    string Get_Stock() const;
  /*****************************************************************/
  /*    Function name:   Get_Type                                   */
  /*    Description:     Will retrieve the object's transaction type. */
  /*    Parameters:      none                                      */
  /*    Return Value:    char                                    */
  /*****************************************************************/
    char Get_Type() const;
  /*****************************************************************/
  /*    Function name:   Get_Share                                   */
  /*    Description:     Will retrieve the object's shares.     */
  /*    Parameters:      none                                      */
  /*    Return Value:    int                                    */
  /*****************************************************************/
    int Get_Share() const; 
  /*****************************************************************/
  /*    Function name:   Get_Price                                   */
  /*    Description:     Will retrieve the object's transaction price. */
  /*    Parameters:      none                                      */
  /*    Return Value:    double                                    */
  /*****************************************************************/
    double Get_Price() const;
  //SETTERS
  /*****************************************************************/
  /*    Function name:   Set_Date                                   */
  /*    Description:     Will set the object's transaction date.    */
  /*    Parameters (In): int dt - date to be placed in an object  */
  /*    Return Value:    none                                      */
  /*****************************************************************/
    void Set_Date(int dt);
  /*****************************************************************/
  /*    Function name:   Set_Stock                                */
  /*    Description:     Will set the object's stock name.        */
  /*    Parameters (In): string st - name to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
    void Set_Stock(string st);
  /*****************************************************************/
  /*    Function name:   Set_Type                                */
  /*    Description:     Will set the object's transaction type.   */
  /*    Parameters (In): char tp - type to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
    void Set_Type(char tp);
  /*****************************************************************/
  /*    Function name:   Set_Share                                */
  /*    Description:     Will set the object's number of shares.   */
  /*    Parameters (In): int shr - shares to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
    void Set_Share(int shr);
  /*****************************************************************/
  /*    Function name:   Set_Price                               */
  /*    Description:     Will set the object's transaction price. */
  /*    Parameters (In): int prc - price to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
    void Set_Price(double prc);

};
