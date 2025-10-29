/*STUDENT.h---- This includes the base class Student and the derived course classes
 * Vanessa Campoe - Section 2 -- -HW6*/

#ifndef STUDENT_H
#define STUDENT_H

#include <string>

using namespace std;

class Student
{
	protected:
		string firstName;
		string lastName;
		string course;
	public:
		Student(const string& first, const string& last, const string& c);	//constructor to set up student object
		virtual ~Student();

		string GetFirstName() const;	//GETTERS:
    		string GetLastName() const;
    		string GetCourse() const;

    		virtual double FinalAverage() const = 0;	//pure virtual functions:
    		virtual int FinalExamGrade() const = 0;
    		
		char GetLetterGrade() const;
};




class EnglishStudent: public Student		//english student drived from student
{
        public:
                EnglishStudent(const string& first, const string& last, int t, int m, int f);	//constructor
		double FinalAverage() const;
		int FinalExamGrade() const;
        private:
                int termPaper;	
                int midterm;
                int finalExam;

        
};

class HistoryStudent: public Student		//history student derived from student
{
        public:
		HistoryStudent(const string& first, const string& last, int a, int p,int m, int f);
		double FinalAverage() const;
		int FinalExamGrade() const;
                
        private:
                int attendance;
                int project;
		int midterm;
                int finalExam;
        
};              
        
class MathStudent: public Student		//math student derived from student 
{               
        public: 
		MathStudent(const string& first, const string& last, int q[], int t1,int t2, int f);
		double FinalAverage() const;
		int FinalExamGrade() const;
		
        private:
                int quizzes[5];			//5 quizzes count toward quiz avg grade
                int test1;
                int test2;
                int finalExam;

};

#endif
