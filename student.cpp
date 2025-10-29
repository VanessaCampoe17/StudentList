//STUDENT.CPP includes the implementation files for student, englishstudent, historystudent, and mathstudent
//Vanessa Campoe -- Section2 -- Assignment6

#include "student.h"

using namespace std;

//STUDENT CLASS

Student::Student(const string& first, const string& last, const string& c)
			:firstName(first), lastName(last), course(c){};		//constructor sets up a student object

Student::~Student(){};

string Student::GetFirstName() const
{
	return firstName;
};
string Student::GetLastName() const
{
	return lastName;
};

string Student::GetCourse() const
{
	return course;
};

char Student::GetLetterGrade() const
{
	double avg = FinalAverage();		//compute char letter grade and return based on numerical score
	if (avg>= 90) 
		return 'A';
	else if (avg>= 80) 
		return 'B';
	else if(avg>= 70) 
		return 'C';
	else if(avg>=60) 
		return 'D';
	else 
		return 'F';
};

//ENGLISHSTUDENT CLASS

EnglishStudent::EnglishStudent(const string& first, const string& last, int t, int m, int f)
	:Student(first, last, "English"), termPaper(t), midterm(m), finalExam(f){};	//default constructor sets up english student, passing into Student 

double EnglishStudent::FinalAverage() const	//compute and return final grade avg
{
	return termPaper * 0.25 + midterm *0.35 + finalExam * 0.40;
};
int EnglishStudent::FinalExamGrade() const
{
	return finalExam;
};
 

//HISTORYSTUDENT CLASS

HistoryStudent::HistoryStudent(const string& first, const string& last, int a, int p,int m, int f)
	:Student(first, last, "History") ,attendance(a), project(p), midterm(m), finalExam(f){};		//constructor sets up history student, passes info into Student 
double HistoryStudent::FinalAverage() const		//compute and return final avg
{
	return attendance *0.10 + project *0.30 +midterm *0.30 + finalExam*0.30;
};
int HistoryStudent::FinalExamGrade() const
{
	return finalExam;
};


//MATHSTUDENT CLASS

MathStudent::MathStudent(const string& first, const string& last, int q[], int t1,int t2, int f)
	:Student(first, last, "Math"), test1(t1),test2(t2),finalExam(f)		//constructor sets up a mathstudent, passing info into Student to initialize
{
	for(int i=0;i<5;i++)
		quizzes[i] = q[i];	//fill in quiz array with corresponding grades
};

double MathStudent::FinalAverage() const
{
	double quizavg = 0.0;			//compute avg using quiz grades and exam grades
	for(int i = 0 ;i<5; i++)
		quizavg += quizzes[i];
	quizavg /= 5.0;
	
	return quizavg * 0.20 + test1 * 0.25 + test2 * 0.25 + finalExam * 0.30;

};
int MathStudent::FinalExamGrade() const
{
	return finalExam;
};

 
               
