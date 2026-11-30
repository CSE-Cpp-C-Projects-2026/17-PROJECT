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
class Hospital
{
private:
    string hospitalID,hospitalName,contactPerson,phoneNumber,address;
public:
    void addHospital()
    {
        cout<<"\nEnter Hospital ID: ";
        cin>>hospitalID;
        cout<<"Enter Hospital Name: ";
        cin.ignore();
        getline(cin,hospitalName);
        cout<<"Enter Contact Person: ";
        getline(cin,contactPerson);
        cout<<"Enter Phone Number: ";
        cin>>phoneNumber;
        cout<<"Enter Address: ";
        cin.ignore();
        getline(cin,address);
        cout<<"\nHospital Registered Successfully!\n";
    }
    void displayHospital()
    {
        cout<<"\n----- Hospital Details -----\n";
        cout<<"Hospital ID: "<<hospitalID<<endl;
        cout<<"Hospital Name: "<<hospitalName<<endl;
        cout<<"Contact Person: "<<contactPerson<<endl;
        cout<<"Phone Number: "<<phoneNumber<<endl;
        cout<<"Address: "<<address<<endl;
    }
    string getHospitalID()
    {
        return hospitalID;
    }
};
void bloodUnitMenu(vector<BloodUnit> &bloodUnits)
{
    int choice;
    do {
        cout<<"\n===== BLOOD UNIT MANAGEMENT =====\n";
        cout<<"1. Add Blood Unit\n";
        cout<<"2. Display All Blood Units\n";
        cout<<"3. Search Blood Unit\n";
        cout<<"4. Back to Main Menu\n";
        cout<< "\nEnter your choice: ";
        cin>>choice;
        switch (choice) {
            case 1: 
            {
                BloodUnit b;
                b.addBloodUnit();
                bloodUnits.push_back(b);
                break;
            }
            case 2:
                if(bloodUnits.empty()){
                    cout<<"\nNo Blood Units Available!\n";
                }
                else{
                    for(int i=0;i<bloodUnits.size();i++) {
                        bloodUnits[i].displayBloodUnit();
                    }
                }
                break;
            case 3: 
            {
                string searchID;
                bool found=false;
                cout<<"\nEnter Blood Unit ID: ";
                cin>>searchID;
                for(int i=0;i<bloodUnits.size();i++) 
                {
                    if(bloodUnits[i].getUnitID()==searchID){
                        bloodUnits[i].displayBloodUnit();
                        found=true;
                        break;
                    }
                }
                if (found==false) {
                    cout<<"\nBlood Unit Not Found\n";
                }
                break;
            }
            case 4:
                cout<<"\nReturning to Main Menu\n";
                break;
            default:
                cout<<"\nInvalid Choice!\n";
        }
    }while(choice!=4);   
}
void hospitalMenu(vector<Hospital>& hospitals)
{
    int choice;
    do
    {
        cout<<"\n========== HOSPITAL MANAGEMENT ==========\n";
        cout<<"1. Register Hospital\n";
        cout<<"2. Display All Hospitals\n";
        cout<<"3. Search Hospital\n";
        cout<<"4. Back to Main Menu\n";
        cout<<"\nEnter Your Choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                Hospital h;
                h.addHospital();
                hospitals.push_back(h);
                break;
            }
            case 2:
            {
                if(hospitals.empty())
                    cout<<"\nNo Hospitals Registered!\n";
                else
                    for(int i=0;i<hospitals.size();i++)
                        hospitals[i].displayHospital();
                break;
            }
            case 3:
            {
                string searchID;
                bool found=false;
                cout<<"\nEnter Hospital ID: ";
                cin>>searchID;
                for(int i=0;i<hospitals.size();i++)
                {
                    if(hospitals[i].getHospitalID()==searchID)
                    {
                        hospitals[i].displayHospital();
                        found=true;
                        break;
                    }
                }
                if(!found)
                    cout<<"\nHospital Not Found!\n";
                break;
            }
            case 4:
                cout<<"\nReturning to Main Menu...\n";
                break;
            default:
                cout<<"\nInvalid Choice! Try Again.\n";
        }
    }while(choice!=4);
}
int main()
{
    int choice;
    vector<BloodUnit>bloodUnits;
    vector<Hospital>hospitals;
do {
    displaymenu();
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice){
            case 1:
                cout<<"Blood Unit Management selected.\n";
                break;
          case 2:
    hospitalMenu(hospitals);
    break;3
    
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
