#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
#include <cctype>
using namespace std;

void writeString(ofstream& file,const string& value);
bool readString(ifstream& file,string& value);

bool parseValidDate(const string& value,time_t& result)
{
    if(value.size()!=10||value[2]!='-'||value[5]!='-') return false;
    for(int i=0;i<10;i++)
        if(i!=2&&i!=5&&!isdigit(static_cast<unsigned char>(value[i]))) return false;
    int day,month,year;
    if(sscanf(value.c_str(),"%2d-%2d-%4d",&day,&month,&year)!=3) return false;
    if(year<1900||month<1||month>12||day<1||day>31) return false;
    tm date={};
    date.tm_mday=day;
    date.tm_mon=month-1;
    date.tm_year=year-1900;
    date.tm_isdst=-1;
    result=mktime(&date);
    tm* check=localtime(&result);
    return check&&check->tm_mday==day&&check->tm_mon==month-1&&check->tm_year==year-1900;
}
bool isDateNotFuture(const string& value)
{
    time_t entered;
    if(!parseValidDate(value,entered)) return false;
    tm* nowPtr=nullptr;
    time_t now=time(nullptr);
    nowPtr=localtime(&now);
    if(!nowPtr) return false;
    tm today=*nowPtr;
    today.tm_hour=0; today.tm_min=0; today.tm_sec=0; today.tm_isdst=-1;
    return difftime(entered,mktime(&today))<=0;
}
bool isExpiryAfterCollection(const string& collection,const string& expiry)
{
    time_t c,e;
    return parseValidDate(collection,c)&&parseValidDate(expiry,e)&&difftime(e,c)>0;
}
void readNonEmptyToken(const string& prompt,string& value)
{
    do {
        cout<<prompt;
        cin>>value;
        if(value.empty()) cout<<"This field cannot be empty. Try again.\n";
    } while(value.empty());
}
void readPositiveDouble(const string& prompt,double& value)
{
    while(true) {
        cout<<prompt;
        if(cin>>value&&value>0) return;
        cout<<"Enter a valid number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
}
void readPositiveInt(const string& prompt,int& value)
{
    while(true) {
        cout<<prompt;
        if(cin>>value&&value>0) return;
        cout<<"Enter a whole number greater than zero.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
}
void readPastOrTodayDate(const string& prompt,string& value)
{
    do {
        cout<<prompt;
        cin>>value;
        if(!isDateNotFuture(value))
            cout<<"Invalid date. Enter a real date in DD-MM-YYYY format, not in the future.\n";
    } while(!isDateNotFuture(value));
}
class BloodUnit 
{
private:
    string unitID,bloodGroup,componentType,collectionDate,expiryDate,testingStatus,storageLocation,unitStatus;
    double quantity;
public:
    void addBloodUnit()
    {
        readNonEmptyToken("\nEnter Blood Unit ID: ",unitID);
        readNonEmptyToken("Enter Blood Group: ",bloodGroup);
        readNonEmptyToken("Enter Component Type: ",componentType);
        readPastOrTodayDate("Enter Collection Date (DD-MM-YYYY): ",collectionDate);
        do {
            cout<<"Enter Expiry Date (DD-MM-YYYY): ";
            cin>>expiryDate;
            if(!isExpiryAfterCollection(collectionDate,expiryDate))
                cout<<"Expiry date must be a valid date after collection date.\n";
        } while(!isExpiryAfterCollection(collectionDate,expiryDate));
        readPositiveDouble("Enter Quantity (ml): ",quantity);
        readNonEmptyToken("Enter Testing Status: ",testingStatus);
        readNonEmptyToken("Enter Storage Location: ",storageLocation);
        unitStatus="Available";
        cout<<"\nBlood Unit Details Entered Successfully!\n";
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
void saveBinary(ofstream& file)
{
    writeString(file,unitID);
    writeString(file,bloodGroup);
    writeString(file,componentType);
    writeString(file,collectionDate);
    writeString(file,expiryDate);
    file.write(reinterpret_cast<const char*>(&quantity),sizeof(quantity));
    writeString(file,testingStatus);
    writeString(file,storageLocation);
    writeString(file,unitStatus);
}
bool loadBinary(ifstream& file)
{
    if(!readString(file,unitID)) return false;
    if(!readString(file,bloodGroup)) return false;
    if(!readString(file,componentType)) return false;
    if(!readString(file,collectionDate)) return false;
    if(!readString(file,expiryDate)) return false;
    if(!file.read(reinterpret_cast<char*>(&quantity),sizeof(quantity))) return false;
    if(!readString(file,testingStatus)) return false;
    if(!readString(file,storageLocation)) return false;
    if(!readString(file,unitStatus)) return false;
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
        readNonEmptyToken("\nEnter Hospital ID: ",hospitalID);
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        do {
            cout<<"Enter Hospital Name: ";
            getline(cin,hospitalName);
            if(hospitalName.empty()) cout<<"Hospital name cannot be empty.\n";
        } while(hospitalName.empty());
        do {
            cout<<"Enter Contact Person: ";
            getline(cin,contactPerson);
            if(contactPerson.empty()) cout<<"Contact person cannot be empty.\n";
        } while(contactPerson.empty());
        readNonEmptyToken("Enter Phone Number: ",phoneNumber);
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        do {
            cout<<"Enter Address: ";
            getline(cin,address);
            if(address.empty()) cout<<"Address cannot be empty.\n";
        } while(address.empty());
        cout<<"\nHospital Details Entered Successfully!\n";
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
    void saveBinary(ofstream& file)
    {
        writeString(file,hospitalID);
        writeString(file,hospitalName);
        writeString(file,contactPerson);
        writeString(file,phoneNumber);
        writeString(file,address);
    }
    bool loadBinary(ifstream& file)
    {
        if(!readString(file,hospitalID)) return false;
        if(!readString(file,hospitalName)) return false;
        if(!readString(file,contactPerson)) return false;
        if(!readString(file,phoneNumber)) return false;
        if(!readString(file,address)) return false;
        return true;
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
        readNonEmptyToken("\nEnter Request ID: ",requestID);
        readNonEmptyToken("Enter Hospital ID: ",hospitalID);
        readNonEmptyToken("Enter Blood Group: ",bloodGroup);
        readNonEmptyToken("Enter Component Type: ",componentType);
        readPositiveInt("Enter Number of Units: ",units);
        readNonEmptyToken("Enter Urgency (Normal/Urgent/Emergency): ",urgency);
        readPastOrTodayDate("Enter Request Date (DD-MM-YYYY): ",requestDate);
        status="Submitted";
        cout<<"\nBlood Request Details Entered Successfully!\n";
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
    void saveBinary(ofstream& file)
    {
        writeString(file,requestID);
        writeString(file,hospitalID);
        writeString(file,bloodGroup);
        writeString(file,componentType);
        file.write(reinterpret_cast<const char*>(&units),sizeof(units));
        writeString(file,urgency);
        writeString(file,requestDate);
        writeString(file,status);
    }
    bool loadBinary(ifstream& file)
    {
        if(!readString(file,requestID)) return false;
        if(!readString(file,hospitalID)) return false;
        if(!readString(file,bloodGroup)) return false;
        if(!readString(file,componentType)) return false;
        if(!file.read(reinterpret_cast<char*>(&units),sizeof(units))) return false;
        if(!readString(file,urgency)) return false;
        if(!readString(file,requestDate)) return false;
        if(!readString(file,status)) return false;
        return true;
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
void saveBinaryRecords(vector<BloodUnit>& bloodUnits,vector<Hospital>& hospitals,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations,int allocationCounter)
{
    ofstream file("BloodBankBackup.dat",ios::binary);
    if(!file)
    {
        cout<<"Unable to create binary backup file!\n";
        return;
    }
    try
    {
        size_t unitCount=bloodUnits.size();
        size_t hospitalCount=hospitals.size();
        size_t requestCount=requests.size();
        size_t allocationCount=allocations.size();
        file.write(reinterpret_cast<const char*>(&unitCount),sizeof(unitCount));
        for(size_t i=0;i<unitCount;i++) bloodUnits[i].saveBinary(file);
        file.write(reinterpret_cast<const char*>(&hospitalCount),sizeof(hospitalCount));
        for(size_t i=0;i<hospitalCount;i++) hospitals[i].saveBinary(file);
        file.write(reinterpret_cast<const char*>(&requestCount),sizeof(requestCount));
        for(size_t i=0;i<requestCount;i++) requests[i].saveBinary(file);
        file.write(reinterpret_cast<const char*>(&allocationCount),sizeof(allocationCount));
        for(size_t i=0;i<allocationCount;i++)
        {
            writeString(file,allocations[i].allocationID);
            writeString(file,allocations[i].requestID);
            writeString(file,allocations[i].unitID);
            writeString(file,allocations[i].issueDate);
            writeString(file,allocations[i].receivingRepresentative);
            writeString(file,allocations[i].status);
        }
        file.write(reinterpret_cast<const char*>(&allocationCounter),sizeof(allocationCounter));
        if(!file) throw runtime_error("A write operation failed.");
        cout<<"\nComplete Binary Backup Saved Successfully!\n";
    }
    catch(exception& e)
    {
        cout<<"\nBinary Saving Error: "<<e.what()<<endl;
    }
}
void loadBinaryRecords(vector<BloodUnit>& bloodUnits,vector<Hospital>& hospitals,vector<BloodRequest>& requests,vector<AllocationRecord>& allocations,int& allocationCounter)
{
    ifstream file("BloodBankBackup.dat",ios::binary);
    if(!file)
    {
        cout<<"No Binary Backup Found!\n";
        return;
    }
    try
    {
        size_t count;
        vector<BloodUnit> loadedUnits;
        vector<Hospital> loadedHospitals;
        vector<BloodRequest> loadedRequests;
        vector<AllocationRecord> loadedAllocations;
        int loadedCounter=0;
        if(!file.read(reinterpret_cast<char*>(&count),sizeof(count))||count>100000) throw runtime_error("Invalid blood unit count.");
        for(size_t i=0;i<count;i++)
        {
            BloodUnit b;
            if(!b.loadBinary(file)) throw runtime_error("Incomplete blood unit record.");
            loadedUnits.push_back(b);
        }
        if(!file.read(reinterpret_cast<char*>(&count),sizeof(count))||count>100000) throw runtime_error("Invalid hospital count.");
        for(size_t i=0;i<count;i++)
        {
            Hospital h;
            if(!h.loadBinary(file)) throw runtime_error("Incomplete hospital record.");
            loadedHospitals.push_back(h);
        }
        if(!file.read(reinterpret_cast<char*>(&count),sizeof(count))||count>100000) throw runtime_error("Invalid request count.");
        for(size_t i=0;i<count;i++)
        {
            BloodRequest r;
            if(!r.loadBinary(file)) throw runtime_error("Incomplete request record.");
            loadedRequests.push_back(r);
        }
        if(!file.read(reinterpret_cast<char*>(&count),sizeof(count))||count>100000) throw runtime_error("Invalid allocation count.");
        for(size_t i=0;i<count;i++)
        {
            AllocationRecord a;
            if(!readString(file,a.allocationID)||!readString(file,a.requestID)||!readString(file,a.unitID)||!readString(file,a.issueDate)||!readString(file,a.receivingRepresentative)||!readString(file,a.status))
                throw runtime_error("Incomplete allocation record.");
            loadedAllocations.push_back(a);
        }
        if(!file.read(reinterpret_cast<char*>(&loadedCounter),sizeof(loadedCounter))) throw runtime_error("Missing allocation counter.");
        bloodUnits=loadedUnits;
        hospitals=loadedHospitals;
        requests=loadedRequests;
        allocations=loadedAllocations;
        allocationCounter=loadedCounter;
        cout<<"\nComplete Binary Backup Loaded Successfully!\n";
    }
    catch(exception& e)
    {
        cout<<"\nBinary Loading Error: "<<e.what()<<endl;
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
                bool duplicate=false;
                for(auto& existing:bloodUnits)
                    if(existing.getUnitID()==b.getUnitID()) duplicate=true;
                if(duplicate)
                    cout<<"Duplicate Blood Unit ID! Record not added.\n";
                else {
                    bloodUnits.push_back(b);
                    cout<<"Blood Unit Added Successfully!\n";
                }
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
                bool duplicate=false;
                for(auto& existing:hospitals)
                    if(existing.getHospitalID()==h.getHospitalID()) duplicate=true;
                if(duplicate)
                    cout<<"Duplicate Hospital ID! Record not added.\n";
                else {
                    hospitals.push_back(h);
                    cout<<"Hospital Registered Successfully!\n";
                }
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
void requestMenu(vector<BloodRequest>& requests,vector<Hospital>& hospitals){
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
                bool duplicate=false,hospitalExists=false;
                for(auto& existing:requests)
                    if(existing.getRequestID()==r.getRequestID()) duplicate=true;
                for(auto& hospital:hospitals)
                    if(hospital.getHospitalID()==r.getHospitalID()) hospitalExists=true;
                if(duplicate)
                    cout<<"Duplicate Request ID! Record not added.\n";
                else if(!hospitalExists)
                    cout<<"Hospital ID not found! Register the hospital first.\n";
                else {
                    requests.push_back(r);
                    cout<<"Blood Request Submitted Successfully!\n";
                }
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
    time_t expiryTime;
    if(!parseValidDate(expiryDate,expiryTime)) return false;
    time_t now=time(nullptr);
    tm* todayPtr=localtime(&now);
    if(!todayPtr) return false;
    tm today=*todayPtr;
    today.tm_hour=0; today.tm_min=0; today.tm_sec=0; today.tm_isdst=-1;
    tm expiry=*localtime(&expiryTime);
    expiry.tm_hour=23; expiry.tm_min=59; expiry.tm_sec=59; expiry.tm_isdst=-1;
    return mktime(&expiry)>=mktime(&today);
}
int daysUntilExpiry(string expiryDate)
{
    time_t expiryTime;
    if(!parseValidDate(expiryDate,expiryTime)) return -999;
    time_t now=time(nullptr);
    tm* todayPtr=localtime(&now);
    if(!todayPtr) return -999;
    tm today=*todayPtr;
    today.tm_hour=0; today.tm_min=0; today.tm_sec=0; today.tm_isdst=-1;
    tm expiry=*localtime(&expiryTime);
    expiry.tm_hour=0; expiry.tm_min=0; expiry.tm_sec=0; expiry.tm_isdst=-1;
    return static_cast<int>(difftime(mktime(&expiry),mktime(&today))/86400);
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
                        readPastOrTodayDate("Enter Issue Date (DD-MM-YYYY): ",allocations[i].issueDate);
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
                bloodUnitMenu(bloodUnits);
                break;
          case 2:
    hospitalMenu(hospitals);
    break;
       case 3:
    requestMenu(requests,hospitals);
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
                saveBinaryRecords(bloodUnits,hospitals,requests,allocations,allocationCounter);
                break;
            case 10:
                loadBinaryRecords(bloodUnits,hospitals,requests,allocations,allocationCounter);
                break;
            default:
                cout<<"Invalid choice! Try again.\n";
        }
    }while(choice!=8);
    return 0;
}