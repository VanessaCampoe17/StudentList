//Vanessa Campoe -- Section 1 -- Assignment6 -- MAIN.CPP

#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstring>

#include "studentlist.h"
#include "student.h"
using namespace std;

int main()
{
	StudentList list;	//StudentList type list
	char choice;		//to hold menu choice
	char filename[31];	//to hold import and export filenames
	
	cout<<"\t\t*** Student List menu ***" <<endl;
	cout<<"I\tImport students from a file"<<endl;
	cout<<"S\tShow a student list (brief)" <<endl;
	cout<<"E\tExport a grade report (to file)"<<endl;
	cout<<"M\tShow this Menu"<<endl;
	cout<<"Q\tQuit Program"<<endl;

	do
	{	
		cout<<"Enter option: ";
		cin>> choice;
		choice = toupper(choice);	//convert to uppercase

		switch(choice)
		{
			case 'I':		//import file 
			{
				cout<<"Enter a file name:";
				cin>>filename;
				
				if(!list.ImportFile(filename))	//mkae sure vaid filename 
					cout<<"Invalid file. No data imported."<<endl;
				else
					break;
				break;
			}
			case 'S':		//show brief list
			{	
				list.ShowList();
				break;
			}	
			case 'E':		//export info to file
			{
				cout<<"Enter a file name:";
                                cin>>filename;

				if(!list.CreateReportFile(filename))	//make sure valid file is used
					cout<<"Invalid file. No data exported."<<endl;
			
				break;
			}
			case 'M':		//show menu again
			{
				cout<<"\t\t*** Student List menu ***" <<endl;
        			cout<<"I\tImport sudents from a file"<<endl;
        			cout<<"S\tShow a student list (brief)" <<endl;
        			cout<<"E\tExport this a grade report (to file)"<<endl;
        			cout<<"M\tShow this Menu"<<endl;
      				cout<<"Q\tQuit Program"<<endl;  			
			}
			case 'Q':		//quit
			{
				cout<<"Goodbye!"<<endl;
				break;
			}
			default:
			{
				cout<<"Invalid choice. Try again"<<endl;
		
			}
		}
	}while (choice != 'Q');
return 0;
}
