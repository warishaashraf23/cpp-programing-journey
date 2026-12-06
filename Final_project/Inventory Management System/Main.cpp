#include<iostream>
 #include <limits>
 #include<conio.h>
#include<fstream>
using namespace std;
struct  product
{
    int pid;
    char pname [30];
    int  balance;
};
struct  purchase
{
    int prid;
    int pid;
    int qty;
    int ppu;//ppu stands for price per unit
};
struct  sales
{
    int salid;
    int pid;
    int qty;
    int  ppu;
    int revenue;
};
void Addproduct ()
{
    product p;
    cout<<"Add product data";
    cin>>p.pid;
    cin>>p.pname;
    cin>>p.balance;
    ofstream ofs ("product.file",ios_base::app);
    ofs.write (reinterpret_cast<char*>(&p),sizeof(p));
    ofs.close();
    }
void Addpurchase ()
{
    purchase pr;
    cout<<"Add purchase data";
    cin>>pr.prid;
    cin>>pr.pid;
    cin>>pr.qty;
    cin>>pr.ppu;
    ofstream ofs ("purchase.file",ios_base::app);
    ofs.write (reinterpret_cast<char*>(&pr),sizeof(pr));
    ofs.close ();
}
void Addsales ()
{
    sales s;
    cout<<"Add sales data";
    cin>>s.salid;
    cin>>s.pid;
    cin>>s.qty;
    cin>>s.ppu;
    cin>>s.revenue;
    ofstream ofs ("sales.file",ios_base::app);
    ofs.write (reinterpret_cast<char*>(&s),sizeof(s));
    ofs.close ();
}
void AddData ()
 {
 while (1)
{
     char ch;
     cin>>ch;
     system ("cls");
    cout<<"Enter an option from the menu"<<endl;
    cout<<"1.Addproduct"<<endl;
    cout<<"2.Addpurchase"<<endl;
    cout<<"3.Addsales"<<endl;
    cout<<"4.Exit"<<endl;
    ch=getche ();
if (ch=='1')
{
Addproduct ();
}
else if (ch=='2')
{
 Addpurchase ();
}
else if (ch=='3')
{
 Addsales ();
}
else if (ch=='4')
{
break;
}
else
{
    cout<<"You entered Invalid choice"<<endl;
}
}
getch();
}
void addproduct()
{
    product p,t;//p checks new product or t checks already exist id
    int found=0;
    cout<<"Add product id\n ";
    cin>>p.pid;
    ifstream ifs ("product.file",ios_base::app);
    while(ifs.read (reinterpret_cast<char*>(&t),sizeof(t)))
    {
        if (t.pid==p.pid)
        {
            found=1;
            break;
        }
    }
    ifs.close ();
    if (found==1)
    {
        cout<<"Product id is already present"<<endl;
    }
    else
    {
        cout<<"Product name is\n";
        cin.ignore();//it skip the leftover new line 
        cin.getline (p.pname,30);//getline ignores the spaces
        cout<<"Enter balance\n";
        cin>>p.balance;
    ofstream ofs ("product.file",ios_base::app);
    ofs.write(reinterpret_cast<char*>(&p),sizeof(p));
    ofs.close();
    cout<<"New product added successfully";
    }
}
void displayproduct()
{
    product p;
    ifstream ifs ("product.file",ios_base::app);
    while(ifs.read (reinterpret_cast<char*>(&p),sizeof(p)))
    {
    cout<<"*****Product Data*****"<<endl;
    cout<<"Product id is\n";
    cout<<p.pid;
    cout<<"Product name is\n";
    cout<<p.pname;
    cout<<"Product balance is\n";
    cout<<p.balance;
    }
    ifs.close ();
}
void modifyproduct()
{
    product p;
    int i;
    cout<<"Give product id you want to modify"<<endl;
    cin>>i;
    ifstream ifs ("product.file");
    ofstream ofs ("temp.file");
    while(ifs.read (reinterpret_cast<char*>(&p),sizeof(p)))
{
    if (p.pid==i)
    {
    cout<<"**Enter new Product Data**"<<endl;
    cout<<"Product id is\n";
    cin>>p.pid;
    cout<<"Product name is\n";
    cin>>p.pname;
     cout<<"Product balance is\n";
    cin>>p.balance;
    }
    else{
        cout<<"Product does not exist";
    }
    ofs.write (reinterpret_cast<char*>(&p),sizeof(p));
}
    ofs.close ();
    ifs.close();
    //copying back to original file
    ofstream ofs2 ("product.file");
    ifstream ifs2 ("temp.file");
    while(ifs2.read (reinterpret_cast<char*>(&p),sizeof(p)))
{
    ofs2.write (reinterpret_cast<char*>(&p),sizeof(p));
}
    ofs2.close ();
    ifs2.close();
    cout<<"DATA SUCCESSFULLY MODIFIED"<<endl; 
     getch(); 
}
void deleteproduct()
{
    product p;
    int i;
    cout<<"Give product id you want to be deleted"<<endl;
    cin>>i;
    ifstream ifs ("product.file");
    ofstream ofs ("temp.file");
    while(ifs.read (reinterpret_cast<char*>(&p),sizeof(p)))
{
    if (p.pid!=i)
    {
    ofs.write (reinterpret_cast<char*>(&p),sizeof(p));
    }
}
    ofs.close ();
    ifs.close();
    //copying back to original file
    ofstream ofs2 ("product.file");
    ifstream ifs2 ("temp.file");
    while(ifs2.read (reinterpret_cast<char*>(&p),sizeof(p)))
{
     ofs2.write (reinterpret_cast<char*>(&p),sizeof(p));
}
    ofs2.close ();
    ifs2.close();
    cout<<"DATA SUCCESSFULLY DELETED"<<endl; 
}
void purchaseproduct()
{
    product p;
    purchase pr;
    int id;
    int found=0;
     cout<<"Purchase  id is"<<endl;
     cin>>id;
     ifstream ifs ("product.file");
    while(ifs.read (reinterpret_cast<char*>(&p),sizeof(p)))
    {
    if (p.pid==id)
    {
        found=1;
        break;
    }
}
    ifs.close();
    if (found==0)
    {
        cout<<"Product does not exist";
    }
    else
    {
    cout<<"Product  id is"<<endl;
    cin>>pr.pid;
    cout<<"Quantity of product"<<endl;
    cin>>pr.qty;
    cout<<"Price per unit of product"<<endl;
    cin>>pr.ppu;
    p.balance = p.balance + pr.qty;
    }
    ofstream ofs("purchase.file",ios_base::app);
    ofs.write (reinterpret_cast<char*>(&pr),sizeof(pr));
    ofs.close ();
}
void displaypurchases()
{
    purchase pr;
     ifstream ifs ("purchase.file");
     while(ifs.read (reinterpret_cast<char*>(&pr),sizeof(pr)))
     {
    cout<<"*****Purchase Data*****"<<endl;
     cout<<"Purchase id is\n";
     cout<<pr.prid;
    cout<<"Product id is\n";
    cout<<pr.pid;
    cout<<"Product quality is\n";
    cout<<pr.qty;
    cout<<"Product price per unit is\n";
    cout<<pr.ppu;
     }
    ifs.close ();
}
void sellproduct()
{
    product p;
    sales s;
    int id;
    int found=0;
      cout << "Enter product ID to sell: ";
cin>>id;
ifstream ifs ("sales.file",ios_base::app);
ofstream ofs ("temp.file",ios_base::app);
    while(ifs.read (reinterpret_cast<char*>(&s),sizeof(s)))
    {
    if (p.pid==id)
    {
        found=1;
        cout<<"Available balance"<<p.balance<<endl;
         cout<<"Required quantity"<<endl;
         cin>>s.qty;
        if (s.qty>p.balance)
        {
            cout<<"Product quantity is more than stock "<<endl;
        }
        else
        p.balance=p.balance-s.qty;
        cout<<"Sale id of product"<<endl;
    cin>>s.salid;
    cout<<"Product  id is"<<endl;
    cin>>s.pid;
    cout<<"Quantity of product"<<endl;
    cin>>s.qty;
    cout<<"Price per unit of product"<<endl;
    cin>>s.ppu;
    }
    }
    ofs.write (reinterpret_cast<char*>(&s),sizeof(s));
    ofs.close ();
    if (found == 0)
{
    cout << "Product does not exist";
}
}
void displaytransactions()
{
   sales s;
     ifstream ifs ("sales.file",ios_base::app);
    while(ifs.read (reinterpret_cast<char*>(&s),sizeof(s)))
   {
     cout<<"All transactions"<<endl;
    cout<<"Product id is\n";
    cout<<s.pid;
    cout<<"Product sales  id is\n";
    cout<<s.salid;
    cout<<"Product ppu is\n";
    cout<<s.ppu;
    cout<<"Product quantity is\n";
    cout<<s.qty;
   }
    ifs.close ();
}
void displaysales()
{
    sales s;
    ifstream ifs("sales.file");
    cout<<"Sales Data"<<endl;
    while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
    {
        cout<<"Sale ID: "<<s.salid<<endl;
        cout<<"Product ID: "<<s.pid<<endl;
        cout<<"Quantity: "<<s.qty<<endl;
        cout<<"Price per unit: "<<s.ppu<<endl;
        cout<<"Revenue: "<<s.qty*s.ppu<<endl;
    }
    ifs.close();
}
  void revenue ()
  {
    sales s;
int revenue = 0;
ifstream ifs("sales.file");
while(ifs.read(reinterpret_cast<char*>(&s),sizeof(s)))
{
    revenue = revenue+(s.qty*s.ppu);
}
ifs.close();
cout <<"Total Revenue ="<<revenue;
  }
int main () 
{
    while (1)
    {
        int  ch;
    cin>>ch;
         system ("cls");
        cout<<"Main Menu of products"<<endl;
        cout<<"1.Add product"<<endl;
        cout<<"2.Display product "<<endl;
        cout<<"3. Modify  product"<<endl;
        cout<<"4.Delete  product "<<endl;
        cout<<"Main Menue of purchases "<<endl;
        cout<<"5.Purchase  product"<<endl;
        cout<<" 6.Display  purchases "<<endl;
        cout<<"Main Menu of sales"<<endl;
        cout<<"7.Sell product"<<endl;
  cout<<"8.Sale transaction "<<endl;
        cout<<"9.Display sales"<<endl;
        cout<<"10.Display revenue"<<endl;
         cout<<"11.Exit"<<endl;
if (ch==1)
{
  addproduct();
}
else if (ch==2)
{
 displayproduct();
}
else if (ch==3)
{
 modifyproduct();
}
else if (ch==4)
{
  deleteproduct  ();
}
else if (ch==5)
{
   purchaseproduct();
}
else if (ch==6)
{
   displaypurchases() ;
}
else if (ch==7)
{
  sellproduct();
}
else if (ch==8)
{
    displaytransactions ();
}
else if (ch==9)
{
    displaysales ();
}
else if (ch==10)
{
    revenue ();
}
else if (ch==11)
{
    break;
}
else 
{
    cout<<"You entered invalid choice"<<endl;
}
    }
    getch (); 
return 0; 

}
  
