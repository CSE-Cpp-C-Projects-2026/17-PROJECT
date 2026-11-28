#include <iostream>
#include <string>
#include <vector>
using namespace std;
class BloodUnit 
{
private:
    string unitID,bloodGroup,componentType,collectionDate,expiryDate,testingStatus,storageLocation;
    double quantity;
public:
    void addBloodUnit(){
cout<<"\nEnter Blood Unit ID: ";
        cin>>unitID;
        cout<<"Enter Blood Group: ";
        cin>>bloodGroup;
        cout<<"Enter Component Type: ";
        cin>>componentType;
        cout<<"Enter Collection Date: ";
        cin>>collectionDate;
        cout<<"Enter Expiry Date: ";
        cin>>expiryDate;
        cout<<"Enter Quantity (ml): ";
        cin>>quantity;
        cout<<"Enter Testing Status: ";
        cin>>testingStatus;
        cout<<"Enter Storage Location: ";
        cin>>storageLocation;
        cout<<"\nBlood Unit Added Successfully!\n";
    }
    void displayBloodUnit()
    {
        cout<<"\n----- Blood Unit Details -----\n";
        cout<<"Unit ID: "<<unitID<<endl;
        cout<<"Blood Group: "<<bloodGroup<<endl;
        cout<<"Component Type: "<<componentType<<endl;
        cout<<"Collection Date: "<<collectionDate<<endl;
        cout<<"Expiry Date: "<<expiryDate<<endl;
        cout<<"Quantity: "<<quantity<<" ml"<<endl;
        cout<<"Testing Status: "<<testingStatus<<endl;
        cout<<"Storage Location: "<<storageLocation<<endl;
    }
    string getUnitID()
    {
         return unitID;
    }
};
void displaymenu()
{
     cout<<"========================================"<<endl;
    cout<<"       BLOOD BANK MANAGEMENT SYSTEM"<<endl;
    cout<<"========================================"<<endl;
    cout<<"1.Blood Unit Mangagement\n";
  cout<<"2.Hospital Mangagement\n";
  cout<<"3.Blood Request Mangement\n";
  cout<<"4.Compatibility and Availability\n";
  cout<<"5.Allocation and Issue Tracking\n";
  cout<<"6.Reports and Audit History\n";
  cout<<"7.Save Records\n";
cout<<"8.Exit\n";
}
int main()
{
    int choice;
do {
    displaymenu();
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice){
            case 1:
                cout<<"Blood Unit Management selected.\n";
                break;
            case 2:
                cout<<"Hospital Management selected.\n";
                break;
        case 3:
                cout<<"Blood Request Management selected.\n";
                break;
            case 4:
                cout<<"Compatibility and Availability selected.\n";
                break;
      case 5:
                cout<<"Allocation and Issue Tracking selected.\n";
                break;
            case 6:
                cout<<"Reports and Audit History selected.\n";
                break;
            case 7:
                cout<<"Save Records selected.\n";
                break;
            case 8:
                cout<<"Exiting Blood Bank Management System.\n";
                break;
            default:
                cout<<"Invalid choice! Try again.\n";
        }
    }while(choice!=8);
    return 0;
}
