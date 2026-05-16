#pragma once
#include "Circle.h"

namespace Okruznosti {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Сводка для Form1
	/// </summary>
	public ref class Form1 : public System::Windows::Forms::Form
	{
	public:
		// ==================== ГРАФИЧЕСКИЕ ОБЪЕКТЫ ====================
		Graphics^ g;          // Объект для рисования на PictureBox
		Pen^ p;             // Ручка для рисования окружностей
		SolidBrush^ br; // Красная кисть для заливки точек пересечения

		// ==================== ДАННЫЕ ДЛЯ ОКРУЖНОСТЕЙ ====================
		Tcircle* circles;     // Указатель на динамический массив окружностей
		int circleCount;      // Количество добавленных окружностей
		Tcircle** matrix;     // Матрица положений

		// ==================== ДЛЯ МАСШТАБИРОВАНИЯ ====================
		double x_min, x_max, y_min, y_max;  // Границы по осям
		double mx, my;                      // Коэффициенты масштабирования
	private: System::Windows::Forms::Label^ label2;
	public:

		Form1(void)
		{
			InitializeComponent();

			circles = nullptr;
			circleCount = 0;
			matrix = nullptr;

			// Создание графических объектов
			g = pictureBox1->CreateGraphics();
			p = gcnew Pen(Color::Black, 2);
			br = gcnew SolidBrush(Color::Red);
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~Form1()
		{
			// Освобождение памяти под массивы
			if (circles != nullptr) delete[] circles;
			if (matrix != nullptr)
			{
				for (int i = 0; i < circleCount; i++)
					delete[] matrix[i];
				delete[] matrix;
			}

			// Удаление графических объектов
			delete g;
			delete p;
			delete br;

			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::TextBox^ textBox1;
	private: System::Windows::Forms::TextBox^ textBox2;
	private: System::Windows::Forms::TextBox^ textBox3;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::Button^ button2;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ button3;

	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->textBox1 = (gcnew System::Windows::Forms::TextBox());
			this->textBox2 = (gcnew System::Windows::Forms::TextBox());
			this->textBox3 = (gcnew System::Windows::Forms::TextBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->button3 = (gcnew System::Windows::Forms::Button());
			this->label2 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(12, 9);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(95, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Ввод окружности";
			// 
			// textBox1
			// 
			this->textBox1->Location = System::Drawing::Point(15, 25);
			this->textBox1->Name = L"textBox1";
			this->textBox1->Size = System::Drawing::Size(34, 20);
			this->textBox1->TabIndex = 1;
			// 
			// textBox2
			// 
			this->textBox2->Location = System::Drawing::Point(55, 25);
			this->textBox2->Name = L"textBox2";
			this->textBox2->Size = System::Drawing::Size(34, 20);
			this->textBox2->TabIndex = 2;
			// 
			// textBox3
			// 
			this->textBox3->Location = System::Drawing::Point(95, 25);
			this->textBox3->Name = L"textBox3";
			this->textBox3->Size = System::Drawing::Size(34, 20);
			this->textBox3->TabIndex = 3;
			// 
			// button1
			// 
			this->button1->Location = System::Drawing::Point(135, 21);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(69, 26);
			this->button1->TabIndex = 4;
			this->button1->Text = L"Ввести";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &Form1::button1_Click);
			// 
			// listBox1
			// 
			this->listBox1->FormattingEnabled = true;
			this->listBox1->Location = System::Drawing::Point(15, 53);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(189, 238);
			this->listBox1->TabIndex = 5;
			// 
			// button2
			// 
			this->button2->Location = System::Drawing::Point(228, 21);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(88, 26);
			this->button2->TabIndex = 6;
			this->button2->Text = L"Нарисовать";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &Form1::button2_Click);
			// 
			// pictureBox1
			// 
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox1->Location = System::Drawing::Point(228, 53);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(345, 238);
			this->pictureBox1->TabIndex = 7;
			this->pictureBox1->TabStop = false;
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(579, 53);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->Size = System::Drawing::Size(331, 238);
			this->dataGridView1->TabIndex = 8;
			// 
			// button3
			// 
			this->button3->Location = System::Drawing::Point(322, 21);
			this->button3->Name = L"button3";
			this->button3->Size = System::Drawing::Size(75, 26);
			this->button3->TabIndex = 9;
			this->button3->Text = L"Очистить";
			this->button3->UseVisualStyleBackColor = true;
			this->button3->Click += gcnew System::EventHandler(this, &Form1::button3_Click);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(225, 294);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(0, 13);
			this->label2->TabIndex = 10;
			// 
			// Form1
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(922, 382);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->button3);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->button2);
			this->Controls->Add(this->listBox1);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->textBox3);
			this->Controls->Add(this->textBox2);
			this->Controls->Add(this->textBox1);
			this->Controls->Add(this->label1);
			this->Name = L"Form1";
			this->Text = L"Form1";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// ==================== МЕТОДЫ ====================

// ОБНОВЛЕНИЕ СПИСКА ОКРУЖНОСТЕЙ В LISTBOX 
// (чтобы при внесении новой окружности она туда добавилась)
		void UpdateCircleList()
		{
			listBox1->Items->Clear();
			for (int i = 0; i < circleCount; i++)
			{
				listBox1->Items->Add("Окружность " + (i + 1) + ": (" +
					circles[i].a.ToString() + ", " +
					circles[i].b.ToString() + ") r=" +
					circles[i].r.ToString());
			}
		}

		// ДОБАВЛЕНИЕ ОКРУЖНОСТИ В МАССИВ
		void AddCircle(double a, double b, double r)
		{
			// Создаём новый временный массив на 1 элемент больше
			Tcircle* newCircles = new Tcircle[circleCount + 1];
			//Копируем в него все старые окружности
			for (int i = 0; i < circleCount; i++)
				newCircles[i] = circles[i];
			//Добавляем новую окружность в конец массива
			newCircles[circleCount] = Tcircle(a, b, r);

			//Удаляем старый массив
			if (circles != nullptr) delete[] circles;
			//Перенаправляем указатель на новый массив
			circles = newCircles;
			//Увеличиваем счётчик окружностей на 1
			circleCount++;
		}

		// ОТРИСОВКА ОКРУЖНОСТЕЙ
		void DrawAll()
		{
			if (circleCount == 0) return;

			//ШАГ 1: НАХОДИМ ГРАНИЦЫ ДЛЯ МАСШТАБИРОВАНИЯ
			// Для каждой окружности нужно учесть её центр (a, b) и радиус r,
			// чтобы окружность полностью поместилась в PictureBox.
			// Левая граница = a - r, правая = a + r
			// Нижняя граница = b - r, верхняя = b + r

			// Сначала берём первую окружность как начальные значения
			x_min = circles[0].a - circles[0].r;
			x_max = circles[0].a + circles[0].r;
			y_min = circles[0].b - circles[0].r;
			y_max = circles[0].b + circles[0].r;

			//Алгоритм поиска минимумов и максимумов
			for (int i = 0; i < circleCount; i++)
			{
				double left = circles[i].a - circles[i].r; // левая граница
				double right = circles[i].a + circles[i].r; //правая
				double bottom = circles[i].b - circles[i].r; //нижняя
				double top = circles[i].b + circles[i].r;  //верхняя

				// Обновляем минимумы и максимумы
				if (left < x_min) x_min = left;
				if (right > x_max) x_max = right;
				if (bottom < y_min) y_min = bottom;
				if (top > y_max) y_max = top;
			}

			// Добавляем запас 10%
			// Это нужно, чтобы график не прилипал к границам PictureBox

			double dx = (x_max - x_min) * 0.1;
			double dy = (y_max - y_min) * 0.1;
			x_min -= dx; x_max += dx;
			y_min -= dy; y_max += dy;

			//ШАГ 2: ВЫЧИСЛЯЕМ МАСШТАБЫ
			// w - ширина PictureBox в пикселях
			// h - высота PictureBox в пикселях

			int w = pictureBox1->Width;
			int h = pictureBox1->Height;

			// mx = сколько пикселей приходится на 1 единицу по оси X
			// my = сколько пикселей приходится на 1 единицу по оси Y
			mx = w / (x_max - x_min);
			my = h / (y_max - y_min);

			//ШАГ 3: ОЧИЩАЕМ И РИСУЕМ ОСИ
			g->Clear(Color::White);

			p->Color = Color::Gray;
			p->Width = 1;

			// Вычисляем положение точки (0,0) в экранных координатах
			int x_cent = (int)(mx * (0 - x_min));
			int y_cent = (int)(my * (y_max - 0));
			//рисуем оси коорднат
			g->DrawLine(p, 0, y_cent, w, y_cent);
			g->DrawLine(p, x_cent, 0, x_cent, h);

			// ШАГ 4: РИСУЕМ ОКРУЖНОСТИ
			p->Color = Color::Black;
			p->Width = 2;

			for (int i = 0; i < circleCount; i++)
			{
				// Пересчёт центра окружности в экранные координаты
				// cx, cy - центр окружности на экране
				//   x_экран = mx * (x_мат - x_min)
				//   y_экран = my * (y_max - y_мат)
				int cx = (int)(mx * (circles[i].a - x_min));
				int cy = (int)(my * (y_max - circles[i].b));
				// Пересчёт радиуса в экранные координаты
				int rx = (int)(mx * circles[i].r);
				int ry = (int)(my * circles[i].r);

				g->DrawEllipse(p, cx - rx, cy - ry, 2 * rx, 2 * ry);
			}
		}

		// ОТРИСОВКА ТОЧЕК ПЕРЕСЕЧЕНИЯ
		void Peresech()
		{
			// Если матрица не построена или нет ни одной окружности, выходим
			if (matrix == nullptr || circleCount == 0) return;

			//ПЕРЕБИРАЕМ ВСЕ ПАРЫ ОКРУЖНОСТЕЙ
			for (int i = 0; i < circleCount; i++)
			{
				for (int j = i + 1; j < circleCount; j++)
				{
					if (matrix[i][j].prov == 3)  // если окружности пересекаются
					{
						//ПОЛУЧАЕМ КООРДИНАТЫ ТОЧЕК ПЕРЕСЕЧЕНИЯ
						double x1 = matrix[i][j].peresech1.x;
						double y1 = matrix[i][j].peresech1.y;
						double x2 = matrix[i][j].peresech2.x;
						double y2 = matrix[i][j].peresech2.y;

						//ПЕРЕСЧЁТ В ЭКРАННЫЕ КООРДИНАТЫ
						//   x_экран = mx * (x_мат - x_min)
						//   y_экран = my * (y_max - y_мат)
						int sx1 = (int)(mx * (x1 - x_min));
						int sy1 = (int)(my * (y_max - y1));
						int sx2 = (int)(mx * (x2 - x_min));
						int sy2 = (int)(my * (y_max - y2));

						p->Color = Color::Red;
						br->Color = Color::Red;

						//рисуем первую точку пересечения
						g->DrawEllipse(p, sx1 - 3, sy1 - 3, 6, 6);
						g->FillEllipse(br, sx1 - 3, sy1 - 3, 6, 6);

						// Если координаты первой и второй точек не совпадают,
						// значит это две разные точки (обычный случай)
						// Если совпадают — это касание (одна точка), рисуем только одну
						if (x1 != x2 || y1 != y2)
						{
							g->DrawEllipse(p, sx2 - 3, sy2 - 3, 6, 6);
							g->FillEllipse(br, sx2 - 3, sy2 - 3, 6, 6);
						}
					}
				}
			}
		}

		// Вывод координат точек пересечения в label1
		void PrintPoints()
		{
			// Если матрица не построена, выходим
			if (matrix == nullptr) return;

			// Строка для накопления результата
			String^ result = "";

			// Перебираем все пары окружностей (i < j)
			for (int i = 0; i < circleCount; i++)
			{
				for (int j = i + 1; j < circleCount; j++)
				{
					// Если окружности пересекаются (prov == 3)
					if (matrix[i][j].prov == 3)
					{
						// Получаем координаты точек пересечения
						double x1 = matrix[i][j].peresech1.x;
						double y1 = matrix[i][j].peresech1.y;
						double x2 = matrix[i][j].peresech2.x;
						double y2 = matrix[i][j].peresech2.y;

						// Округляем до 2 знаков после запятой
						String^ x1_str = x1.ToString("F2");
						String^ y1_str = y1.ToString("F2");
						String^ x2_str = x2.ToString("F2");
						String^ y2_str = y2.ToString("F2");

						// Добавляем информацию о паре окружностей
						result += "Окр" + (i + 1) + " и Окр" + (j + 1) + ": ";

						// Первая точка
						result += "(" + x1_str + ";" + y1_str + ")";

						// Если вторая точка отличается от первой (не касание)
						if (x1 != x2 || y1 != y2)
						{
							result += " и (" + x2_str + ";" + y2_str + ")";
						}

						result += "\n";
					}
				}
			}

			// Выводим результат в label2
			if (result == "")
				label2->Text = "Точек пересечения нет";
			else
				label2->Text = "Точки пересечения:\n" + result;
		}

		// ВЫВОД МАТРИЦЫ В DATA GRID VIEW
		void ShowMatrix()
		{
			// Для построения матрицы нужно минимум 2 окружности
			// (иначе таблица будет 1x1 или пустая)
			if (circleCount < 2) return;

			// функция из Circle.h / Fun.cpp
			// Она создаёт двумерный массив Tcircle размером n x n
			// и заполняет его, вызывая Peresech() для каждой пары (i, j)
			matrix = MatrixPeresech(circles, circleCount);

			// Устанавливаем количество строк = количество столбцов = количество окружностей
			dataGridView1->RowCount = circleCount;
			dataGridView1->ColumnCount = circleCount;

			// Заголовки столбцов и строк - номера окружностей
			for (int i = 0; i < circleCount; i++)
			{
				dataGridView1->Columns[i]->HeaderText = Convert::ToString(i + 1);
				dataGridView1->Rows[i]->HeaderCell->Value = Convert::ToString(i + 1);
			}

			//ЗАПОЛНЯЕМ ТАБЛИЦУ ТЕКСТОВЫМИ ЗНАЧЕНИЯМИ
			for (int i = 0; i < circleCount; i++)
			{
				for (int j = 0; j < circleCount; j++)
				{
					int prov = matrix[i][j].prov;
					String^ text = "";
					if (prov == 1) text = "вложенные";
					else if (prov == 2) text = "уединённые";
					else if (prov == 3) text = "пересекаются";
					else text = "совпадают";

					dataGridView1->Rows[i]->Cells[j]->Value = text;
				}
			}
		}

		// ОЧИСТКА ВСЕХ ДАННЫХ
		void ClearAll()
		{
			//УДАЛЯЕМ МАССИВ ОКРУЖНОСТЕЙ
			if (circles != nullptr) delete[] circles;
			circles = nullptr;
			circleCount = 0;

			//УДАЛЯЕМ МАТРИЦУ ПОЛОЖЕНИЙ
			if (matrix != nullptr)
			{
				for (int i = 0; i < circleCount; i++)
					delete[] matrix[i];
				delete[] matrix;
				matrix = nullptr;
			}

			//ОЧИЩАЕМ ЭЛЕМЕНТЫ УПРАВЛЕНИЯ
			listBox1->Items->Clear();
			dataGridView1->Rows->Clear();
			dataGridView1->ColumnCount = 0;
			g->Clear(Color::White);

			//ОЧИЩАЕМ ПОЛЯ ВВОДА
			textBox1->Text = "";
			textBox2->Text = "";
			textBox3->Text = "";
		}

		// ==================== ОБРАБОТЧИКИ КНОПОК ====================
		
		// КНОПКА "Ввести"
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		if (textBox1->Text == "" || textBox2->Text == "" || textBox3->Text == "")
		{
			MessageBox::Show("Введите a, b, r!");
			return;
		}

		double a = Convert::ToDouble(textBox1->Text);
		double b = Convert::ToDouble(textBox2->Text);
		double r = Convert::ToDouble(textBox3->Text);

		if (r <= 0)
		{
			MessageBox::Show("Радиус должен быть положительным!");
			return;
		}

		AddCircle(a, b, r);
		UpdateCircleList();

		textBox1->Text = "";
		textBox2->Text = "";
		textBox3->Text = "";
	}

		   // КНОПКА "Нарисовать"
private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
	if (circleCount < 2)
	{
		MessageBox::Show("Нужно минимум 2 окружности!");
		return;
	}

	DrawAll();
	ShowMatrix();
	Peresech();
	PrintPoints();
}
	   // КНОПКА "Очистить"
private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
	ClearAll();
}
};
}
