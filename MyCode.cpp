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
void bloodUnitMenu(vector<BloodUnit> & bloodUnits)
{
    int choice;

    do
    {
        cout<<"\nBLOOD UNIT MANAGEMENT "<<endl;
        cout<<"1. Add Blood Units "<<endl;
        cout<<"2. Display All Blood Units "<<endl;
        cout<<"3. Search Blood Unit "<<endl;
        cout<<"4. Back to Main Menu "<<endl;

        cout<<"\nEnter Your Choice : "<<endl;
        cin>>choice;

        switch (choice)
        {
            case 1:
            {
                BloodUnit b;
                b.addBloodUnit();
                bloodUnits.push_back(b);
                break;
            }

            case 2:
            if(bloodUnits.empty())
            {
                cout<<"\nNo Blood Units Available !!!"<<endl;
            }

            else
            {
                for(int i=0;i<bloodUnits.size();i++)
                {
                    bloodUnits[i].displayBloodUnit();
                }
            }
            break;
            
            case 3:
            {
                string searchID;
                bool found=false;

                cout<<"Enter Unit ID : "<<endl;
                cin>>searchID;

                for(int i=0;i<bloodUnits.size();i++)
                {
                    if(bloodUnits[i].getUnitID()==searchID)
                    {
                        bloodUnits[i].displayBloodUnit();
                        found=true;
                        break;
                    }
                }

                if(!found)
                {
                    cout<<"\nBlood Unit Not Found !!!"<<endl;
                }
                break;
            }

            case 4:
            cout<<"\nReturning to Main Menu "<<endl;
            break;

            default:
            cout<<"\nInvalid Choice !!!"<<endl;
        }

    }while(choice !=4);
}
int main()
{
    int choice;
    vector<BloodUnit>bloodUnits;
do {
    displaymenu();
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice){
            case 1:
            bloodUnitMenu(bloodUnits);
                break;
            case 2:
                cout<<"Hospital Management selected."<<endl;
                break;
        case 3:
                cout<<"Blood Request Management selected."<<endl;
                break;
            case 4:
                cout<<"Compatibility and Availability selected."<<endl;
                break;
      case 5:
                cout<<"Allocation and Issue Tracking selected."<<endl;
                break;
            case 6:
                cout<<"Reports and Audit History selected."<<endl;
                break;
            case 7:
                cout<<"Save Records selected."<<endl;
                break;
            case 8:
                cout<<"Exiting Blood Bank Management System."<<endl;
                break;
            default:
                cout<<"Invalid choice! Try again."<<endl;
        }
    }while(choice!=8);
    return 0;
}
