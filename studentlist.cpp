/* Vanessa Campoe - Assignment 6 - Section2 - STUDENTLIST.CPP*/ 

#include <iostream>
#include "studentlist.h"
#include "student.h"

#include <fstream>
#include <iomanip>

using namespace std;

//STUDENTLIST//

StudentList::StudentList()	//set up empty list
{
	capacity =10;
	count =0;
	students = new Student*[capacity];		//dyanimcally allocate a new list of Student
}

StudentList::~StudentList()
{
	for(int i=0;i<count;i++)			//loop through and delete each student
		delete students[i];
	delete [] students;

}

void StudentList::AddStudent(Student *s)
{
	if(count== capacity)				//resize if reached cap, then add 1 student
		Resize();	
	students[count++] =s;
}

void StudentList::Resize()
{
	capacity *= 2;					//dynamically resize the array with new capacity
	Student** newArr = new Student*[capacity];
	for(int i=0;i<count; i++)
		newArr[i] = students[i];
	delete [] students;
	students = newArr;
}

bool StudentList::ImportFile(const char* filename)
{
	int numStudents;

	ifstream inFile(filename);
	

	if(!inFile)			//check for proper file
		return 0;

	inFile >> numStudents;			//get first int on the file, num of students
	inFile.ignore();			//ignore new line 

	for (int i=0 ;i< numStudents; i++)
	{
		string nameLine, dataLine;
		getline(inFile, nameLine);	//get first  2 lines of data that include name and student 							info
		getline(inFile, dataLine);
		size_t comma = nameLine.find(',');	//search for position of comma in nameLine string
		string last = nameLine.substr(0,comma);	//set last name to everything before the comma
		string first = nameLine.substr(comma +1); //set first name to everything after the comma

		if(!first.empty() && first[0] ==' ')
			first = first.substr(1);	//make sure there are no leading spaces

		istringstream iss(dataLine);
		string course;
		iss>>course;				//read in course

		if(course == "English")			//create new student depending on course type
		{
			int term, mid, finalExam;
			iss >> term >>mid>> finalExam;
			AddStudent(new EnglishStudent(first,last,term,mid,finalExam));
		}
		else if( course == "History")
		{
			int att, proj, mid, finalExam;
			iss >> att >> proj >> mid >> finalExam;
			AddStudent(new HistoryStudent(first, last, att, proj, mid, finalExam));
		}
		else if(course == "Math")
		{
			int quizzes[5], test1, test2, finalExam;
			for (int j=0; j<5; j++)		//loop through to get 5 quiz scores
				iss>>quizzes[j];
			iss>>test1>>test2>>finalExam;
			AddStudent(new MathStudent(first,last,quizzes,test1,test2,finalExam));
		}
	}
	return true;
}


bool StudentList::CreateReportFile(const char* filename)
{
	int gradeCount[5] = {0}; 		//track grade distribution
	
	ofstream outFile(filename);
	if(!outFile)				//check for proper filename 
		 return false;
	outFile<<"Student Grade Summary" <<endl;
	outFile<<"---------------------"<<endl;
	
	for(int i=0; i<count; i++)	//loop thorugh students
	{
		Student* s =students[i];
		string currentCourse = s->GetCourse();	//get course

		if( i ==0 || s->GetCourse() != students[i-1]->GetCourse())	//if this is the first report of the course, add proper heading info 
		{
			outFile<< currentCourse << " Class\n\n";
			outFile<<setw(40) << left << "Student Name"
			<<setw(15) << left << "Final Exam"
			<<setw(15) << left << "Final Avg"
			<<setw(15) << left << "Letter Grade" << endl;
			outFile<<"-----------------------------------------------------------------------------------\n";
		}
		outFile<< setw(40) << left << (s->GetLastName() + ", " + s->GetFirstName())
			<<setw(15) << left << s->FinalExamGrade()
			<<setw(15) << left << s->FinalAverage()
			<<setw(15) << left << s->GetLetterGrade()<<endl<<endl;  
	
		        char grade = s->GetLetterGrade();	//adjust array based on letter distribution
        		if(grade== 'A')
                		gradeCount[0]++;
        		if(grade== 'B')
                		gradeCount[1]++;
        		if(grade== 'C')
                		gradeCount[2]++;
        		if(grade== 'D')
                		gradeCount[3]++;
        		if(grade== 'F')
                		gradeCount[4]++;
	}

						//print grade distribution table 
	outFile<<"OVERALL GRADE DISTRIBUTION"<<endl;
	outFile<<"A:\t" << gradeCount[0]<<endl;
	outFile<<"B:\t" << gradeCount[1]<<endl;
	outFile<<"C:\t" << gradeCount[2]<<endl;
	outFile<<"D:\t" << gradeCount[3]<<endl;
	outFile<<"F:\t" << gradeCount[4]<<endl;
	
	outFile.close();
	return true;
}



void StudentList::ShowList() const  // print basic list data
{
	for(int i=0; i<count; i++)
	{
		Student *s =students[i];
		cout<< s->GetLastName() << ", " << s->GetFirstName() << " - " << s->GetCourse() <<endl;
	}
}



