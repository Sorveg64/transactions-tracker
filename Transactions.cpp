/************************************************************/
/* Author: Keith Groves */
/* Major: Computer Science */
/* Creation Date: 11/2/2025 */
/* Due Date: November 11, 2025 */
/* Course: CSC237 010 */
/* Professor Name: Dr. Taqueer Hussain */
/* Assignment: Project #2 */
/* Filename: Transactions.cpp */
/* Purpose: properly implements the Transactions class from the
Transactions.h file. A basic constructor will initialize the member 
variables as the default values. accessor functions will return member variable
data (date, stock, type, shares, price) unaltered. mutater functions will allow
the user to directly modify member variable data. */
/************************************************************/

#include <iostream>
#include <iomanip>
#include "Transactions.h"

using namespace std;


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
Transactions::Transactions(int dt, string st, char tp, int shr, double prc) 
{
    date = dt;
    stock = st;
    type = tp;
    shares = shr;
    price = prc;
}

  /*****************************************************************/
  /*    Function name:   Get_Date                                   */
  /*    Description:     Will retrieve the object's date.        */
  /*    Parameters:      none                                      */
  /*    Return Value:    int                                    */
  /*****************************************************************/
int Transactions::Get_Date() const
{
    return date;
}

  /*****************************************************************/
  /*    Function name:   Get_Stock                                   */
  /*    Description:     Will retrieve the object's stock name.     */
  /*    Parameters:      none                                      */
  /*    Return Value:    string                                    */
  /*****************************************************************/
string Transactions::Get_Stock() const
{
    return stock;
}

  /*****************************************************************/
  /*    Function name:   Get_Type                                   */
  /*    Description:     Will retrieve the object's transaction type. */
  /*    Parameters:      none                                      */
  /*    Return Value:    char                                    */
  /*****************************************************************/
char Transactions::Get_Type() const
{
    return type;
}

  /*****************************************************************/
  /*    Function name:   Get_Share                                   */
  /*    Description:     Will retrieve the object's shares.     */
  /*    Parameters:      none                                      */
  /*    Return Value:    int                                    */
  /*****************************************************************/
int Transactions::Get_Share() const
{
    return shares;
}

  /*****************************************************************/
  /*    Function name:   Get_Price                                   */
  /*    Description:     Will retrieve the object's transaction price. */
  /*    Parameters:      none                                      */
  /*    Return Value:    double                                    */
  /*****************************************************************/
double Transactions::Get_Price() const
{
    return price;
}

  /*****************************************************************/
  /*    Function name:   Set_Date                                   */
  /*    Description:     Will set the object's transaction date.    */
  /*    Parameters (In): int dt - date to be placed in an object  */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void Transactions::Set_Date(int dt)
{
    date = dt;
}

  /*****************************************************************/
  /*    Function name:   Set_Stock                                */
  /*    Description:     Will set the object's stock name.        */
  /*    Parameters (In): string st - name to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void Transactions::Set_Stock(string st)
{
    stock = st;
}

  /*****************************************************************/
  /*    Function name:   Set_Type                                */
  /*    Description:     Will set the object's transaction type.   */
  /*    Parameters (In): char tp - type to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void Transactions::Set_Type(char tp)
{
    type = tp;
}

  /*****************************************************************/
  /*    Function name:   Set_Share                                */
  /*    Description:     Will set the object's number of shares.   */
  /*    Parameters (In): int shr - shares to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void Transactions::Set_Share(int shr)
{
    shares = shr;
}

  /*****************************************************************/
  /*    Function name:   Set_Price                               */
  /*    Description:     Will set the object's transaction price. */
  /*    Parameters (In): int prc - price to be placed in an object. */
  /*    Return Value:    none                                      */
  /*****************************************************************/
void Transactions::Set_Price(double prc)
{
    price = prc;
}
