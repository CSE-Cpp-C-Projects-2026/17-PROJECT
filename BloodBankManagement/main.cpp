#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>
#include <fstream>
#include <sstream>
using namespace std;
class BloodUnit 
{
private:
    string unitID,bloodGroup,componentType,collectionDate,expiryDate,testingStatus,storageLocation,unitStatus;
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
        unitStatus="Available";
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
    
string getBloodGroup()
{
    return bloodGroup;
}
string getComponentType()
{
    return componentType;
}
string getTestingStatus()
{
    return testingStatus;
}
string getExpiryDate()
{
    return expiryDate;
}
string getUnitStatus()
{
    return unitStatus;
}
void setUnitStatus(string status)
{
    unitStatus=status;
}
void saveToText(ofstream& file)
{
    file<<unitID<<"|"<<bloodGroup<<"|"<<componentType<<"|"<<collectionDate<<"|"<<expiryDate<<"|"<<quantity<<"|"<<testingStatus<<"|"<<storageLocation<<"|"<<unitStatus<<endl;
}
bool loadFromText(ifstream& file)
{
    string line;
    if(!getline(file,line)) return false;
    stringstream ss(line);
    string value;
    getline(ss,unitID,'|');
    getline(ss,bloodGroup,'|');
    getline(ss,componentType,'|');
    getline(ss,collectionDate,'|');
    getline(ss,expiryDate,'|');
    getline(ss,value,'|');
    quantity=stod(value);
    getline(ss,testingStatus,'|');
    getline(ss,storageLocation,'|');
    getline(ss,unitStatus);
    return true;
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
cout<<"9. Save Binary Backup\n";
cout<<"10. Load Binary Backup\n";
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
    void saveToText(ofstream& file)
{
    file<<hospitalID<<"|"<<hospitalName<<"|"<<contactPerson<<"|"<<phoneNumber<<"|"<<address<<endl;
}
bool loadFromText(ifstream& file)
{
    string line;
    if(!getline(file,line)) return false;
    stringstream ss(line);
    getline(ss,hospitalID,'|');
    getline(ss,hospitalName,'|');
    getline(ss,contactPerson,'|');
    getline(ss,phoneNumber,'|');
    getline(ss,address);
    return true;
}
    string getHospitalID()
    {
        return hospitalID;
    }
};
class BloodRequest
{
private:
    string requestID,hospitalID,bloodGroup,componentType,urgency,requestDate,status;
    int units;
public:
    void addRequest()
    {
        cout<<"\nEnter Request ID: ";
        cin>>requestID;
        cout<<"Enter Hospital ID: ";
        cin>>hospitalID;
        cout<<"Enter Blood Group: ";
        cin>>bloodGroup;
        cout<<"Enter Component Type: ";
        cin>>componentType;
        cout<<"Enter Number of Units: ";
        cin>>units;
        cout<<"Enter Urgency (Normal/Urgent/Emergency): ";
        cin>>urgency;
        cout<<"Enter Request Date (DD-MM-YYYY): ";
        cin>>requestDate;
        status="Submitted";
        cout<<"\nBlood Request Submitted Successfully!\n";
    }
    void displayRequest()
    {
        cout<<"\n----- Blood Request Details -----\n";
        cout<<"Request ID: "<<requestID<<endl;
        cout<<"Hospital ID: "<<hospitalID<<endl;
        cout<<"Blood Group: "<<bloodGroup<<endl;
        cout<<"Component Type: "<<componentType<<endl;
        cout<<"Units Required: "<<units<<endl;
        cout<<"Urgency: "<<urgency<<endl;
        cout<<"Request Date: "<<requestDate<<endl;
        cout<<"Status: "<<status<<endl;
    }
    void saveToText(ofstream& file)
{
    file<<requestID<<"|"<<hospitalID<<"|"<<bloodGroup<<"|"<<componentType<<"|"<<units<<"|"<<urgency<<"|"<<requestDate<<"|"<<status<<endl;
}
bool loadFromText(ifstream& file)
{
    string line,value;
    if(!getline(file,line)) return false;
    stringstream ss(line);
    getline(ss,requestID,'|');
    getline(ss,hospitalID,'|');
    getline(ss,bloodGroup,'|');
    getline(ss,componentType,'|');
    getline(ss,value,'|');
    units=stoi(value);
    getline(ss,urgency,'|');
    getline(ss,requestDate,'|');
    getline(ss,status);
    return true;
}
    string getRequestID()
    {
        return requestID;
    }string getHospitalID()
{
    return hospitalID;
}
string getBloodGroup()
{
    return bloodGroup;
}
string getComponentType()
{
    return componentType;
}
string getStatus()
{
    return status;
}
int getUnits()
{
    return units;
}
void setStatus(string newStatus)
{
    status=newStatus;
}
    void updateStatus()
    {
        cout<<"\nCurrent Status: "<<status<<endl;
        cout<<"1. Under Review\n2. Allocated\n3. Partially Allocated\n4. Fulfilled\n5. Cancelled\n";
        int choice;
        cout<<"Select New Status: ";
        cin>>choice;
        switch(choice)
        {
            case 1: 
            status="Under Review";
             break;
            case 2: 
            status="Allocated"; 
            break;
            case 3:
             status="Partially Allocated";
              break;
            case 4:
             status="Fulfilled";
              break;
            case 5:
             status="Cancelled";
              break;
            default: 
            cout<<"Invalid Status Choice!\n";
             return;
        }
        cout<<"Request Status Updated Successfully!\n";
    }
};
struct AllocationRecord
{
    string allocationID;
    string requestID;
    string unitID;
    string issueDate;
    string receivingRepresentative;
    string status;
};
void writeString(ofstream& file,const string& value)
{
    size_t length=value.size();
    file.write(reinterpret_cast<const char*>(&length),sizeof(length));
    file.write(value.c_str(),length);
}
bool readString(ifstream& file,string& value)
{
    size_t length;
    if(!file.read(reinterpret_cast<char*>(&length),sizeof(length)))
        return false;
    if(length>100000)
        throw runtime_error("Invalid string length in binary file!");
    value.resize(length);
    if(length>0&&!file.read(&value[0],length))
        throw runtime_error("Incomplete binary record!");
    return true;
}
void saveBinaryRecords(vector<AllocationRecord>& allocations)
{
    ofstream file("Allocations.dat",ios::binary);
    if(!file)
    {
        cout<<"Unable to create binary file!\n";
        return;
    }
    size_t count=allocations.size();
    file.write(reinterpret_cast<const char*>(&count),sizeof(count));
    for(int i=0;i<allocations.size();i++)
    {
        writeString(file,allocations[i].allocationID);
        writeString(file,allocations[i].requestID);
        writeString(file,allocations[i].unitID);
        writeString(file,allocations[i].issueDate);
        writeString(file,allocations[i].receivingRepresentative);
        writeString(file,allocations[i].status);
    }
    if(file)
        cout<<"Binary Allocation Records Saved Successfully!\n";
    else
        cout<<"Error Saving Binary Records!\n";
}
void loadBinaryRecords(vector<AllocationRecord>& allocations)
{
    ifstream file("Allocations.dat",ios::binary);
    if(!file)
    {
        cout<<"No Binary Backup Found. Starting Without Binary Records.\n";
        return;
    }
    try
    {
        size_t count;
        if(!file.read(reinterpret_cast<char*>(&count),sizeof(count))||count>100000)
            throw runtime_error("Invalid binary file!");
        vector<AllocationRecord> loaded;
        for(size_t i=0;i<count;i++)
        {
            AllocationRecord a;
            if(!readString(file,a.allocationID)||
               !readString(file,a.requestID)||
               !readString(file,a.unitID)||
               !readString(file,a.issueDate)||
               !readString(file,a.receivingRepresentative)||
               !readString(file,a.status))
                throw runtime_error("Incomplete binary record!");
            loaded.push_back(a);
        }
        allocations=loaded;
        cout<<"Binary Allocation Records Loaded Successfully!\n";
    }
    catch(exception& e)
    {
        cout<<"Binary Loading Error: "<<e.what()<<endl;
    }
}
void saveAllRecords(vector<BloodUnit>& bloodUnits,vector<Hospital>& hospitals,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations,int allocationCounter)
{
    try
    {
        ofstream unitFile("BloodUnits.txt");
        ofstream hospitalFile("Hospitals.txt");
        ofstream requestFile("Requests.txt");
        ofstream allocationFile("Allocations.txt");
        ofstream counterFile("Counter.txt");
        if(!unitFile||!hospitalFile||!requestFile||!allocationFile||!counterFile)
            throw runtime_error("Unable to open data files for saving!");
        for(int i=0;i<bloodUnits.size();i++)
            bloodUnits[i].saveToText(unitFile);
        for(int i=0;i<hospitals.size();i++)
            hospitals[i].saveToText(hospitalFile);
        for(int i=0;i<requests.size();i++)
            requests[i].saveToText(requestFile);
        for(int i=0;i<allocations.size();i++)
        {
            allocationFile<<allocations[i].allocationID<<"|"<<allocations[i].requestID<<"|"<<allocations[i].unitID<<"|"<<allocations[i].issueDate<<"|"<<allocations[i].receivingRepresentative<<"|"<<allocations[i].status<<endl;
        }
        counterFile<<allocationCounter;
        cout<<"\nAll Records Saved Successfully!\n";
    }
    catch(exception& e)
    {
        cout<<"\nSaving Error: "<<e.what()<<endl;
    }
}
void loadAllRecords(vector<BloodUnit>& bloodUnits,vector<Hospital>& hospitals,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations,int& allocationCounter)
{
    try
    {
        ifstream unitFile("BloodUnits.txt");
        ifstream hospitalFile("Hospitals.txt");
        ifstream requestFile("Requests.txt");
        ifstream allocationFile("Allocations.txt");
        ifstream counterFile("Counter.txt");
        bloodUnits.clear();
        hospitals.clear();
        requests.clear();
        allocations.clear();
        BloodUnit b;
        while(unitFile&&b.loadFromText(unitFile))
        {
            bloodUnits.push_back(b);
            b=BloodUnit();
        }
        Hospital h;
        while(hospitalFile&&h.loadFromText(hospitalFile))
        {
            hospitals.push_back(h);
            h=Hospital();
        }
        BloodRequest r;
        while(requestFile&&r.loadFromText(requestFile))
        {
            requests.push_back(r);
            r=BloodRequest();
        }
        string line;
        while(getline(allocationFile,line))
        {
            if(line.empty()) continue;
            stringstream ss(line);
            AllocationRecord a;
            getline(ss,a.allocationID,'|');
            getline(ss,a.requestID,'|');
            getline(ss,a.unitID,'|');
            getline(ss,a.issueDate,'|');
            getline(ss,a.receivingRepresentative,'|');
            getline(ss,a.status);
            allocations.push_back(a);
        }
        if(counterFile)
            counterFile>>allocationCounter;
        cout<<"\nSaved Records Loaded Successfully!\n";
    }
    catch(exception& e)
    {
        cout<<"\nLoading Error: "<<e.what()<<endl;
    }
}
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
void requestMenu(vector<BloodRequest>& requests){
    int choice;
    do
    {
        cout<<"\n========== BLOOD REQUEST MANAGEMENT ==========\n";
        cout<<"1. Submit Blood Request\n";
        cout<<"2. Display All Requests\n";
        cout<<"3. Search Request\n";
        cout<<"4. Update Request Status\n";
        cout<<"5. Back to Main Menu\n";
        cout<<"Enter Your Choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                BloodRequest r;
                r.addRequest();
                requests.push_back(r);
                break;
            }
            case 2:
            {
                if(requests.empty())
                    cout<<"\nNo Requests Available!\n";
                else
                    for(int i=0;i<requests.size();i++)
                        requests[i].displayRequest();
                break;
            }
            case 3:
            {
                string searchID;
                bool found=false;
                cout<<"Enter Request ID: ";
                cin>>searchID;
                for(int i=0;i<requests.size();i++)
                {
                    if(requests[i].getRequestID()==searchID)
                    {
                        requests[i].displayRequest();
                        found=true;
                        break;
                    }
                }
                if(!found)
                    cout<<"\nRequest Not Found!\n";
                break;
            }
            case 4:
            {
                string searchID;
                bool found=false;
                cout<<"Enter Request ID: ";
                cin>>searchID;
                for(int i=0;i<requests.size();i++)
                {
                    if(requests[i].getRequestID()==searchID)
                    {
                        requests[i].updateStatus();
                        found=true;
                        break;
                    }
                }
                if(!found)
                    cout<<"\nRequest Not Found!\n";
                break;
            }
            case 5:
                cout<<"\nReturning to Main Menu...\n";
                break;
            default:
                cout<<"\nInvalid Choice!\n";
        }
    }while(choice!=5);
}
bool isCompatible(string donor,string receiver)
{
    if(donor==receiver)
        return true;
    if(receiver=="AB+")
        return true;
    if(receiver=="AB-")
        return donor=="O-"||donor=="A-"||donor=="B-"||donor=="AB-";
    if(receiver=="A+")
        return donor=="O+"||donor=="O-"||donor=="A+"||donor=="A-";
    if(receiver=="A-")
        return donor=="O-"||donor=="A-";
    if(receiver=="B+")
        return donor=="O+"||donor=="O-"||donor=="B+"||donor=="B-";
    if(receiver=="B-")
        return donor=="O-"||donor=="B-";
    if(receiver=="O+")
        return donor=="O+"||donor=="O-";
    if(receiver=="O-")
        return donor=="O-";
    return false;
}
bool isNotExpired(string expiryDate)
{
    int day,month,year;
    if(sscanf(expiryDate.c_str(),"%d-%d-%d",&day,&month,&year)!=3)
        return false;
    time_t now=time(nullptr);
    tm expiry={};
    expiry.tm_mday=day;
    expiry.tm_mon=month-1;
    expiry.tm_year=year-1900;
    expiry.tm_hour=23;
    expiry.tm_min=59;
    expiry.tm_sec=59;
    time_t expiryTime=mktime(&expiry);
    return expiryTime>=now;
}
int daysUntilExpiry(string expiryDate)
{
    int day,month,year;
    if(sscanf(expiryDate.c_str(),"%d-%d-%d",&day,&month,&year)!=3)
        return -999;
    time_t now=time(nullptr);
    tm today=*localtime(&now);
    today.tm_hour=0;
    today.tm_min=0;
    today.tm_sec=0;
    time_t todayTime=mktime(&today);
    tm expiry={};
    expiry.tm_mday=day;
    expiry.tm_mon=month-1;
    expiry.tm_year=year-1900;
    expiry.tm_hour=0;
    expiry.tm_isdst=-1;
    time_t expiryTime=mktime(&expiry);
    return static_cast<int>(difftime(expiryTime,todayTime)/86400);
}
void compatibilityMenu(vector<BloodUnit>& bloodUnits)
{
    string requiredGroup,requiredComponent;
    cout<<"\n========== COMPATIBILITY AND AVAILABILITY ==========\n";
    cout<<"Enter Required Blood Group: ";
    cin>>requiredGroup;
    cout<<"Enter Required Component (WholeBlood/RedCells/Plasma/Platelets): ";
    cin>>requiredComponent;
    bool found=false;
    cout<<"\nCompatible Available Blood Units:\n";
    for(int i=0;i<bloodUnits.size();i++)
    {
        if(isCompatible(bloodUnits[i].getBloodGroup(),requiredGroup)&&
           bloodUnits[i].getComponentType()==requiredComponent&&
           bloodUnits[i].getTestingStatus()=="Tested")
        {
            bloodUnits[i].displayBloodUnit();
            found=true;
        }
    }
    if(!found)
        cout<<"\nNo Compatible Tested Units Found!\n";
}
void allocationMenu(vector<BloodUnit>& bloodUnits,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations,int& allocationCounter)
{
    int choice;
    do
    {
        cout<<"\n========== ALLOCATION AND ISSUE TRACKING ==========\n";
        cout<<"1. Allocate Blood Units\n";
        cout<<"2. Issue Reserved Units\n";
        cout<<"3. Display Allocation Records\n";
        cout<<"4. Back to Main Menu\n";
        cout<<"Enter Your Choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                string requestID;
                bool requestFound=false;
                cout<<"Enter Request ID: ";
                cin>>requestID;
                for(int i=0;i<requests.size();i++)
                {
                    if(requests[i].getRequestID()==requestID)
                    {
                        requestFound=true;
                        if(requests[i].getStatus()=="Cancelled"||requests[i].getStatus()=="Fulfilled")
                        {
                            cout<<"This request cannot be allocated!\n";
                            break;
                        }
                        int allocated=0;
                        for(int j=0;j<allocations.size();j++)
                            if(allocations[j].requestID==requestID)
                                allocated++;
                        int remaining=requests[i].getUnits()-allocated;
                        if(remaining<=0)
                        {
                            cout<<"All requested units are already allocated!\n";
                            break;
                        }
                        cout<<"\nEligible Blood Units:\n";
                        for(int j=0;j<bloodUnits.size();j++)
                        {
                            bool compatible;
                            if(requests[i].getComponentType()=="RedCells")
                                compatible=isCompatible(bloodUnits[j].getBloodGroup(),requests[i].getBloodGroup());
                            else
                                compatible=bloodUnits[j].getBloodGroup()==requests[i].getBloodGroup();
                            if(compatible&&bloodUnits[j].getComponentType()==requests[i].getComponentType()&&bloodUnits[j].getTestingStatus()=="Tested"&&bloodUnits[j].getUnitStatus()=="Available"&&isNotExpired(bloodUnits[j].getExpiryDate()))
                                bloodUnits[j].displayBloodUnit();
                        }
                        for(int count=0;count<remaining;count++)
                        {
                            string unitID;
                            bool unitFound=false;
                            cout<<"\nEnter Unit ID to Allocate (0 to stop): ";
                            cin>>unitID;
                            if(unitID=="0")
                                break;
                            for(int j=0;j<bloodUnits.size();j++)
                            {
                                bool compatible;
                                if(requests[i].getComponentType()=="RedCells")
                                    compatible=isCompatible(bloodUnits[j].getBloodGroup(),requests[i].getBloodGroup());
                                else
                                    compatible=bloodUnits[j].getBloodGroup()==requests[i].getBloodGroup();
                                if(bloodUnits[j].getUnitID()==unitID&&compatible&&bloodUnits[j].getComponentType()==requests[i].getComponentType()&&bloodUnits[j].getTestingStatus()=="Tested"&&bloodUnits[j].getUnitStatus()=="Available"&&isNotExpired(bloodUnits[j].getExpiryDate()))
                                {
                                    AllocationRecord a;
                                    allocationCounter++;
                                    a.allocationID="AL"+to_string(allocationCounter);
                                    a.requestID=requestID;
                                    a.unitID=unitID;
                                    a.issueDate="";
                                    a.receivingRepresentative="";
                                    a.status="Reserved";
                                    allocations.push_back(a);
                                    bloodUnits[j].setUnitStatus("Reserved");
                                    unitFound=true;
                                    cout<<"Unit Allocated Successfully! Allocation ID: "<<a.allocationID<<endl;
                                    break;
                                }
                            }
                            if(!unitFound)
                                cout<<"Invalid or unavailable Unit ID! Try Again.\n";
                            else
                                allocated++;
                        }
                        if(allocated>=requests[i].getUnits())
                            requests[i].setStatus("Allocated");
                        else if(allocated>0)
                            requests[i].setStatus("Partially Allocated");
                        break;
                    }
                }
                if(!requestFound)
                    cout<<"\nRequest Not Found!\n";
                break;
            }
            case 2:
            {
                string allocationID;
                bool found=false;
                cout<<"Enter Allocation ID: ";
                cin>>allocationID;
                for(int i=0;i<allocations.size();i++)
                {
                    if(allocations[i].allocationID==allocationID&&allocations[i].status=="Reserved")
                    {
                        cout<<"Enter Issue Date (DD-MM-YYYY): ";
                        cin>>allocations[i].issueDate;
                        cout<<"Enter Receiving Representative: ";
                        cin.ignore();
                        getline(cin,allocations[i].receivingRepresentative);
                        allocations[i].status="Issued";
                        for(int j=0;j<bloodUnits.size();j++)
                            if(bloodUnits[j].getUnitID()==allocations[i].unitID)
                                bloodUnits[j].setUnitStatus("Issued");
                        int issuedCount=0;
                        for(int j=0;j<allocations.size();j++)
                            if(allocations[j].requestID==allocations[i].requestID&&allocations[j].status=="Issued")
                                issuedCount++;
                        for(int j=0;j<requests.size();j++)
                            if(requests[j].getRequestID()==allocations[i].requestID&&issuedCount>=requests[j].getUnits())
                                requests[j].setStatus("Fulfilled");
                        cout<<"\nBlood Unit Issued Successfully!\n";
                        found=true;
                        break;
                    }
                }
                if(!found)
                    cout<<"\nReserved Allocation Not Found!\n";
                break;
            }
            case 3:
            {
                if(allocations.empty())
                    cout<<"\nNo Allocation Records Available!\n";
                else
                    for(int i=0;i<allocations.size();i++)
                    {
                        cout<<"\nAllocation ID: "<<allocations[i].allocationID<<endl;
                        cout<<"Request ID: "<<allocations[i].requestID<<endl;
                        cout<<"Unit ID: "<<allocations[i].unitID<<endl;
                        cout<<"Issue Date: "<<allocations[i].issueDate<<endl;
                        cout<<"Receiving Representative: "<<allocations[i].receivingRepresentative<<endl;
                        cout<<"Status: "<<allocations[i].status<<endl;
                    }
                break;
            }
            case 4:
                cout<<"\nReturning to Main Menu...\n";
                break;
            default:
                cout<<"\nInvalid Choice!\n";
        }
    }while(choice!=4);
}
void reportMenu(vector<BloodUnit>& bloodUnits,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations)
{
    int choice;
    do
    {
        cout<<"\n========== REPORTS AND AUDIT HISTORY ==========\n";
        cout<<"1. Stock Report\n";
        cout<<"2. Near Expiry Units\n";
        cout<<"3. Expired Units\n";
        cout<<"4. Pending Requests\n";
        cout<<"5. Allocation and Issue History\n";
        cout<<"6. Back to Main Menu\n";
        cout<<"Enter Your Choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                string groups[]={"A+","A-","B+","B-","AB+","AB-","O+","O-"};
                string components[]={"WholeBlood","RedCells","Plasma","Platelets"};
                cout<<"\n========== BLOOD STOCK REPORT ==========\n";
                for(int i=0;i<8;i++)
                {
                    for(int j=0;j<4;j++)
                    {
                        int available=0,reserved=0,issued=0,expired=0;
                        for(int k=0;k<bloodUnits.size();k++)
                        {
                            if(bloodUnits[k].getBloodGroup()==groups[i]&&bloodUnits[k].getComponentType()==components[j])
                            {
                                if(bloodUnits[k].getUnitStatus()=="Available"&&bloodUnits[k].getTestingStatus()=="Tested"&&isNotExpired(bloodUnits[k].getExpiryDate()))
                                    available++;
                                else if(bloodUnits[k].getUnitStatus()=="Reserved")
                                    reserved++;
                                else if(bloodUnits[k].getUnitStatus()=="Issued")
                                    issued++;
                                if(daysUntilExpiry(bloodUnits[k].getExpiryDate())<0)
                                    expired++;
                            }
                        }
                        cout<<"\nBlood Group: "<<groups[i]<<" | Component: "<<components[j]<<endl;
                        cout<<"Available: "<<available<<" | Reserved: "<<reserved<<" | Issued: "<<issued<<" | Expired: "<<expired<<endl;
                    }
                }
                break;
            }
            case 2:
            {
                bool found=false;
                cout<<"\n========== NEAR EXPIRY UNITS (WITHIN 7 DAYS) ==========\n";
                for(int i=0;i<bloodUnits.size();i++)
                {
                    int days=daysUntilExpiry(bloodUnits[i].getExpiryDate());
                    if(days>=0&&days<=7&&bloodUnits[i].getUnitStatus()!="Issued")
                    {
                        bloodUnits[i].displayBloodUnit();
                        cout<<"Days Until Expiry: "<<days<<endl;
                        found=true;
                    }
                }
                if(!found)
                    cout<<"No Near Expiry Units Found!\n";
                break;
            }
            case 3:
            {
                bool found=false;
                cout<<"\n========== EXPIRED UNITS ==========\n";
                for(int i=0;i<bloodUnits.size();i++)
                {
                    if(daysUntilExpiry(bloodUnits[i].getExpiryDate())<0)
                    {
                        bloodUnits[i].displayBloodUnit();
                        found=true;
                    }
                }
                if(!found)
                    cout<<"No Expired Units Found!\n";
                break;
            }
            case 4:
            {
                bool found=false;
                cout<<"\n========== PENDING REQUESTS ==========\n";
                for(int i=0;i<requests.size();i++)
                {
                    if(requests[i].getStatus()=="Submitted"||requests[i].getStatus()=="Under Review"||requests[i].getStatus()=="Partially Allocated")
                    {
                        requests[i].displayRequest();
                        found=true;
                    }
                }
                if(!found)
                    cout<<"No Pending Requests!\n";
                break;
            }
            case 5:
            {
                cout<<"\n========== ALLOCATION AND ISSUE HISTORY ==========\n";
                if(allocations.empty())
                    cout<<"No Transaction Records Available!\n";
                else
                {
                    for(int i=0;i<allocations.size();i++)
                    {
                        cout<<"\nAllocation ID: "<<allocations[i].allocationID<<endl;
                        cout<<"Request ID: "<<allocations[i].requestID<<endl;
                        cout<<"Unit ID: "<<allocations[i].unitID<<endl;
                        cout<<"Issue Date: "<<allocations[i].issueDate<<endl;
                        cout<<"Receiving Representative: "<<allocations[i].receivingRepresentative<<endl;
                        cout<<"Transaction Status: "<<allocations[i].status<<endl;
                    }
                }
                break;
            }
            case 6:
                cout<<"\nReturning to Main Menu...\n";
                break;
            default:
                cout<<"Invalid Choice! Try Again.\n";
        }
    }while(choice!=6);
}
int main()
{
    int choice;
    vector<BloodUnit>bloodUnits;
    vector<Hospital>hospitals;
    vector<BloodRequest>requests;
    vector<AllocationRecord> allocations;
int allocationCounter=0;
loadAllRecords(bloodUnits,hospitals,requests,allocations,allocationCounter);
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
    break;
       case 3:
    requestMenu(requests);
    break;
          case 4:
    compatibilityMenu(bloodUnits);
    break;
    case 5:
    allocationMenu(bloodUnits,requests,allocations,allocationCounter);
    break;
            case 6:
    reportMenu(bloodUnits,requests,allocations);
    break;
            case 7:
    saveAllRecords(bloodUnits,hospitals,requests,allocations,allocationCounter);
    break;
            case 8:
                cout<<"Exiting Blood Bank Management System.\n";
                break;
                case 9:
    saveBinaryRecords(allocations);
    break;
case 10:
    loadBinaryRecords(allocations);
    break;
            default:
                cout<<"Invalid choice! Try again.\n";
        }
    }while(choice!=8);
    return 0;
}