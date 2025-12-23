#pragma once

#include "DataStructures.h" 

namespace CppCLRWinFormsProject {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Collections::Generic;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Imaging;
	using namespace System::Threading;
	using namespace System::Diagnostics;
	using namespace System::Windows::Forms::DataVisualization::Charting;

	public ref class Form2 : public System::Windows::Forms::Form
	{
	public:
		Form2(void)
		{
			InitializeComponent();
		}

	protected:
		~Form2()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	private: System::Windows::Forms::MenuStrip^ menuStrip2;
	private: System::Windows::Forms::ToolStripMenuItem^ processToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ trainToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ visualizeBoundariesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ resetNetworkToolStripMenuItem;

	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::NumericUpDown^ numericUpDown1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::Button^ buttonClear;
	private: System::Windows::Forms::Label^ labelEpoch;
	private: System::Windows::Forms::DataVisualization::Charting::Chart^ chartLoss;


	private: System::ComponentModel::Container^ components;

		   List<ClassData^>^ classes;
		   array<Color>^ classColors;
		   Random^ random;

		   int inputSize;
		   int numClasses;

		   array<float, 2>^ weights;
		   array<float>^ biases;

		   float learningRate;
		   int epochs;

		   Bitmap^ backgroundBitmap;

		   bool IsDesignMode()
		   {
			   return (LicenseManager::UsageMode != LicenseUsageMode::Runtime) || this->DesignMode;
		   }

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   System::Windows::Forms::DataVisualization::Charting::ChartArea^ chartArea1 = (gcnew System::Windows::Forms::DataVisualization::Charting::ChartArea());
			   System::Windows::Forms::DataVisualization::Charting::Series^ series1 = (gcnew System::Windows::Forms::DataVisualization::Charting::Series());

			   this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			   this->menuStrip2 = (gcnew System::Windows::Forms::MenuStrip());
			   this->processToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			   this->trainToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			   this->visualizeBoundariesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			   this->resetNetworkToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			   this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			   this->numericUpDown1 = (gcnew System::Windows::Forms::NumericUpDown());
			   this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			   this->buttonClear = (gcnew System::Windows::Forms::Button());
			   this->labelEpoch = (gcnew System::Windows::Forms::Label());
			   this->chartLoss = (gcnew System::Windows::Forms::DataVisualization::Charting::Chart());

			   this->menuStrip2->SuspendLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown1))->BeginInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartLoss))->BeginInit();
			   this->SuspendLayout();

			   this->menuStrip1->Location = System::Drawing::Point(0, 24);
			   this->menuStrip1->Name = L"menuStrip1";
			   this->menuStrip1->Size = System::Drawing::Size(1100, 24);
			   this->menuStrip1->TabIndex = 0;
			   this->menuStrip1->Text = L"menuStrip1";

			   this->menuStrip2->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->processToolStripMenuItem });
			   this->menuStrip2->Location = System::Drawing::Point(0, 0);
			   this->menuStrip2->Name = L"menuStrip2";
			   this->menuStrip2->Size = System::Drawing::Size(1100, 24);
			   this->menuStrip2->TabIndex = 1;

			   this->processToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				   this->trainToolStripMenuItem,
					   this->visualizeBoundariesToolStripMenuItem,
					   this->resetNetworkToolStripMenuItem
			   });
			   this->processToolStripMenuItem->Text = L"Ýþlemler";

			   this->trainToolStripMenuItem->Text = L"1. Aðý Eðit (Linear)";
			   this->trainToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form2::trainToolStripMenuItem_Click);

			   this->visualizeBoundariesToolStripMenuItem->Text = L"2. Karar Sýnýrlarýný Görselleþtir";
			   this->visualizeBoundariesToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form2::visualizeBoundariesToolStripMenuItem_Click);

			   this->resetNetworkToolStripMenuItem->Text = L"Aðý Sýfýrla (Noktalarý Koru)";
			   this->resetNetworkToolStripMenuItem->Click += gcnew System::EventHandler(this, &Form2::resetNetworkToolStripMenuItem_Click);

			   this->pictureBox1->BackColor = System::Drawing::SystemColors::ControlLightLight;
			   this->pictureBox1->Location = System::Drawing::Point(12, 60);
			   this->pictureBox1->Name = L"pictureBox1";
			   this->pictureBox1->Size = System::Drawing::Size(500, 500);
			   this->pictureBox1->TabIndex = 2;
			   this->pictureBox1->TabStop = false;
			   this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form2::pictureBox1_Paint);
			   this->pictureBox1->MouseClick += gcnew System::Windows::Forms::MouseEventHandler(this, &Form2::pictureBox1_MouseClick);

			   this->numericUpDown1->Location = System::Drawing::Point(530, 60);
			   this->numericUpDown1->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 5, 0, 0, 0 });
			   this->numericUpDown1->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 2, 0, 0, 0 });
			   this->numericUpDown1->Size = System::Drawing::Size(120, 20);
			   this->numericUpDown1->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 3, 0, 0, 0 });
			   this->numericUpDown1->ValueChanged += gcnew System::EventHandler(this, &Form2::numericUpDown1_ValueChanged);

			   this->listBox1->FormattingEnabled = true;
			   this->listBox1->Location = System::Drawing::Point(530, 90);
			   this->listBox1->Size = System::Drawing::Size(120, 95);

			   this->buttonClear->Location = System::Drawing::Point(530, 200);
			   this->buttonClear->Text = L"Noktalarý Temizle";
			   this->buttonClear->Size = System::Drawing::Size(120, 30);
			   this->buttonClear->Click += gcnew System::EventHandler(this, &Form2::buttonClear_Click);

			   this->labelEpoch->AutoSize = true;
			   this->labelEpoch->Location = System::Drawing::Point(530, 250);
			   this->labelEpoch->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Bold));
			   this->labelEpoch->Text = L"Durum: Hazýr";

			   chartArea1->Name = L"ChartArea1";
			   chartArea1->AxisX->Title = L"Epoch";
			   chartArea1->AxisY->Title = L"Hata (Loss)";
			   chartArea1->AxisX->MajorGrid->Enabled = false;
			   chartArea1->AxisY->MajorGrid->LineColor = Color::LightGray;
			   chartArea1->AxisY->LabelStyle->Format = "F2";

			   this->chartLoss->ChartAreas->Add(chartArea1);
			   this->chartLoss->Location = System::Drawing::Point(670, 60);
			   this->chartLoss->Name = L"chartLoss";
			   this->chartLoss->Size = System::Drawing::Size(400, 500);
			   this->chartLoss->TabIndex = 15;

			   series1->ChartArea = L"ChartArea1";
			   series1->ChartType = System::Windows::Forms::DataVisualization::Charting::SeriesChartType::Line;
			   series1->Name = L"Error";
			   series1->BorderWidth = 2;
			   series1->Color = Color::Blue;
			   series1->IsVisibleInLegend = false;

			   this->chartLoss->Series->Add(series1);

			   this->ClientSize = System::Drawing::Size(1100, 600);
			   this->Controls->Add(this->chartLoss);
			   this->Controls->Add(this->labelEpoch);
			   this->Controls->Add(this->buttonClear);
			   this->Controls->Add(this->listBox1);
			   this->Controls->Add(this->numericUpDown1);
			   this->Controls->Add(this->pictureBox1);
			   this->Controls->Add(this->menuStrip1);
			   this->Controls->Add(this->menuStrip2);
			   this->MainMenuStrip = this->menuStrip1;
			   this->Text = L"Single Layer Perceptron (Linear Classifier)";
			   this->Load += gcnew System::EventHandler(this, &Form2::Form2_Load);

			   this->menuStrip2->ResumeLayout(false);
			   this->menuStrip2->PerformLayout();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numericUpDown1))->EndInit();
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->chartLoss))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

	private: System::Void Form2_Load(System::Object^ sender, System::EventArgs^ e) {
		if (IsDesignMode()) return;
		classColors = gcnew array<Color>{ Color::Red, Color::Blue, Color::Green, Color::Orange, Color::Purple };
		classes = gcnew List<ClassData^>();
		random = gcnew Random();

		inputSize = 2;
		learningRate = 0.05f;
		epochs = 500;

		InitializeClasses((int)numericUpDown1->Value);
	}

	private: void InitializeNetworkParameters() {
		if (IsDesignMode()) return;
		numClasses = classes->Count;

		weights = gcnew array<float, 2>(numClasses, inputSize);
		biases = gcnew array<float>(numClasses);

		for (int i = 0; i < numClasses; i++) {
			for (int j = 0; j < inputSize; j++) {

				weights[i, j] = (float)(random->NextDouble() * 2.0 - 1.0) * 0.1f;
			}
			biases[i] = 0.0f;
		}

		backgroundBitmap = nullptr;
		if (chartLoss != nullptr && chartLoss->Series["Error"] != nullptr)
			chartLoss->Series["Error"]->Points->Clear();
	}

	private: void InitializeClasses(int count) {
		if (IsDesignMode()) return;
		classes->Clear();
		listBox1->Items->Clear();
		int maxCount = Math::Min(count, classColors->Length);
		for (int i = 0; i < maxCount; i++) {
			ClassData^ cls = gcnew ClassData(i, "Sýnýf " + (i + 1), classColors[i]);
			classes->Add(cls);
			listBox1->Items->Add(cls->Name);
		}
		if (listBox1->Items->Count > 0) listBox1->SelectedIndex = 0;
		InitializeNetworkParameters();
		pictureBox1->Invalidate();
	}

	private: System::Void numericUpDown1_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
		if (!IsDesignMode()) InitializeClasses((int)numericUpDown1->Value);
	}

	private: System::Void buttonClear_Click(System::Object^ sender, System::EventArgs^ e) {
		for each(ClassData ^ cls in classes) cls->Points->Clear();
		InitializeNetworkParameters();
		pictureBox1->Invalidate();
	}

	private: System::Void pictureBox1_MouseClick(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
		if (IsDesignMode() || listBox1->SelectedIndex < 0) return;
		classes[listBox1->SelectedIndex]->Points->Add(e->Location);
		backgroundBitmap = nullptr;
		pictureBox1->Invalidate();
	}

	private: System::Void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		if (IsDesignMode()) return;
		e->Graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

		if (backgroundBitmap != nullptr) e->Graphics->DrawImage(backgroundBitmap, 0, 0);

		float cx = pictureBox1->Width / 2.0f;
		float cy = pictureBox1->Height / 2.0f;
		e->Graphics->DrawLine(Pens::Gray, cx, 0.0f, cx, (float)pictureBox1->Height);
		e->Graphics->DrawLine(Pens::Gray, 0.0f, cy, (float)pictureBox1->Width, cy);

		for each(ClassData ^ cls in classes) {
			Pen^ classPen = gcnew Pen(cls->ClassColor, 2.0f);
			for each(Point p in cls->Points) {
				int s = 4;
				e->Graphics->DrawLine(classPen, p.X, p.Y - s, p.X, p.Y + s);
				e->Graphics->DrawLine(classPen, p.X - s, p.Y, p.X + s, p.Y);
			}
		}
	}

	private: System::Void trainToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		TrainSLP();
	}

	private: System::Void visualizeBoundariesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		GenerateBackgroundVisualization();
	}

	private: System::Void resetNetworkToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		InitializeNetworkParameters();
		pictureBox1->Invalidate();
		labelEpoch->Text = "Að Sýfýrlandý.";
	}

	private: array<float>^ Softmax(array<float>^ logits) {
		float maxL = logits[0];
		for (int i = 1; i < logits->Length; i++) if (logits[i] > maxL) maxL = logits[i];
		double sum = 0.0;
		for (int i = 0; i < logits->Length; i++) sum += Math::Exp(logits[i] - maxL);
		array<float>^ probs = gcnew array<float>(logits->Length);
		for (int i = 0; i < logits->Length; i++) probs[i] = (float)(Math::Exp(logits[i] - maxL) / sum);
		return probs;
	}

	private: array<float>^ ForwardPass(float x, float y) {
		array<float>^ logits = gcnew array<float>(numClasses);
		for (int i = 0; i < numClasses; i++) {
			logits[i] = weights[i, 0] * x + weights[i, 1] * y + biases[i];
		}
		return Softmax(logits);
	}

	private: void TrainSLP() {
		if (IsDesignMode()) return;

		List<PointData^>^ data = gcnew List<PointData^>();
		float cx = pictureBox1->Width / 2.0f;
		float cy = pictureBox1->Height / 2.0f;
		for each(ClassData ^ cls in classes) {
			for each(Point p in cls->Points)
				data->Add(gcnew PointData(cls->Id, 0, (p.X - cx) / cx, (cy - p.Y) / cy));
		}
		if (data->Count == 0) return;

		chartLoss->Series["Error"]->Points->Clear();

		for (int epoch = 0; epoch < epochs; epoch++) {
			float totalLoss = 0.0f;

			for (int i = 0; i < data->Count; i++) {
				int r = random->Next(i, data->Count);
				PointData^ tmp = data[i]; data[i] = data[r]; data[r] = tmp;
			}

			for each(PointData ^ p in data) {
				array<float>^ probs = ForwardPass(p->X, p->Y);

				totalLoss += -Math::Log(Math::Max(1e-9, (double)probs[p->ClassId]));

				for (int i = 0; i < numClasses; i++) {
					float error = probs[i] - (i == p->ClassId ? 1.0f : 0.0f);

					weights[i, 0] -= learningRate * error * p->X;
					weights[i, 1] -= learningRate * error * p->Y;

					biases[i] -= learningRate * error;
				}
			}

			if (epoch % 10 == 0) {
				float avgLoss = totalLoss / data->Count;
				chartLoss->Series["Error"]->Points->AddXY(epoch, avgLoss);
				chartLoss->Update();
				labelEpoch->Text = "Epoch: " + epoch + " | Hata: " + avgLoss.ToString("F3");
				Application::DoEvents();
			}
		}
		labelEpoch->Text = "Lineer Eðitim Tamamlandý!";
		//GenerateBackgroundVisualization();
	}

	private: void GenerateBackgroundVisualization() {
		int w = pictureBox1->Width, h = pictureBox1->Height;
		float cx = w / 2.0f, cy = h / 2.0f;

		backgroundBitmap = gcnew Bitmap(w, h, PixelFormat::Format32bppArgb);
		BitmapData^ bmpData = backgroundBitmap->LockBits(System::Drawing::Rectangle(0, 0, w, h), ImageLockMode::WriteOnly, backgroundBitmap->PixelFormat);

		int bytes = Math::Abs(bmpData->Stride) * h;
		array<Byte>^ rgb = gcnew array<Byte>(bytes);
		IntPtr ptr = bmpData->Scan0;

		for (int y = 0; y < h; y++) {
			for (int x = 0; x < w; x++) {
				// Her piksel için doðrusal tahmin yap
				array<float>^ probs = ForwardPass((x - cx) / cx, (cy - y) / cy);

				int maxC = 0; float maxP = probs[0];
				for (int i = 1; i < numClasses; i++) if (probs[i] > maxP) { maxP = probs[i]; maxC = i; }

				Color c = classColors[maxC];
				int idx = y * bmpData->Stride + x * 4;
				rgb[idx] = c.B; rgb[idx + 1] = c.G; rgb[idx + 2] = c.R; rgb[idx + 3] = 50;
			}
		}
		System::Runtime::InteropServices::Marshal::Copy(rgb, 0, ptr, bytes);
		backgroundBitmap->UnlockBits(bmpData);
		pictureBox1->Invalidate();
	}
	};
}