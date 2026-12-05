void bloodUnitMenu(vector<BloodUnit& bloodUnits)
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
                    bloodUnits[i].displayBloodUnits();
                }
            }
            break;
            
            case 3:
            {
                string searchID;
                bool found=false;

                cout<<"Enter Unit ID : "<<endl;
                cin>>SearchID;

                for(int i=0;i<bloodUnits.size();i++)
                {
                    if(bllodUnits[i].getUnitID()==searchID)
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
            break:

            default:
            cout<<"\nInvalid Choice !!!"<<endl;
        }

    }while(choice !=4);
}