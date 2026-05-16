#include "pch.h" 
#include "Form1.h" 
using namespace System;
using namespace System::Windows::Forms;
int main()
{
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	Application::Run(gcnew Okruznosti::Form1());
	return 0;
}