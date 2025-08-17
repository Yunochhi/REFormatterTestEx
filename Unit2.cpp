//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include "Unit2.h"

//для конвертации в html
#include <System.Character.hpp>
#include <System.Classes.hpp>
#include <System.IOUtils.hpp>

#include <map>
//---------------------------------------------------------------------------
#pragma package(smart_init)

#pragma resource "*.dfm"

TForm2 *Form2;

void RichEditFormatter(TRichEdit* re);
void RichEditInitialize(TRichEdit* re);
void RichEditInitialize(TRichEdit* re);
void SaveRichEditData(TRichEdit* re);
void LoadRichEditData(TRichEdit* re);
void ConvertReToHtml(TRichEdit* re, const String& filename);
String ReToHtmlConverter(TRichEdit* re);
String ColorToHtml(TColor color);

//---------------------------------------------------------------------------
//all files saves in the project dir (win32/Debug/)
//---------------------------------------------------------------------------

__fastcall TForm2::TForm2(TComponent* Owner) : TForm(Owner)
{
	RichEditInitialize(RichEdit1);
	RichEditInitialize(RichEdit2);
}

void __fastcall TForm2::RichEdit1Change(TObject *Sender)
{
	RichEditFormatter(RichEdit1);
}

void __fastcall TForm2::RichEdit2Change(TObject *Sender)
{
	RichEditFormatter(RichEdit2);
}

void __fastcall TForm2::SaveBtn1Click(TObject *Sender)
{
	SaveRichEditData(RichEdit1);
}

void __fastcall TForm2::SaveBtn2Click(TObject *Sender)
{
	SaveRichEditData(RichEdit2);
}

void __fastcall TForm2::LoadBtn1Click(TObject *Sender)
{
	LoadRichEditData(RichEdit1);
}

void __fastcall TForm2::LoadBtn2Click(TObject *Sender)
{
	LoadRichEditData(RichEdit2);
}

//re style formatter
void RichEditFormatter(TRichEdit* re)
{
	TFontStyles styles;
	styles << fsBold << fsItalic << fsUnderline << fsStrikeOut;

	re->SelAttributes->Style = styles;

	re->SelAttributes->Color = clBlue;
}

//re initialize
void RichEditInitialize(TRichEdit* re)
{
	re->Lines->Clear();
	re->SelStart = 0;
}

//save data
void SaveRichEditData(TRichEdit* re)
{
	String path = re->Name;
	if (re->Text != "")
	{
		try
		{
			//plainText
			re->PlainText = true;
			re->Lines->SaveToFile(path + ".txt");

			//rtf
			re->PlainText = false;
			re->Lines->SaveToFile(path + ".rtf");

			//html
			ConvertReToHtml(re, path + ".html");

			re->Lines->Clear();
			ShowMessage(re->Name + " сохранён!(.txt, .rtf, .html)");
		}catch(...) {
			ShowMessage("При сохранении RichEdit'a произошла ошибка!");
		}
	}
	else ShowMessage("Заполните поле для ввода!");
}

//load data from rtf
void LoadRichEditData(TRichEdit* re)
{
	String path = re->Name + ".rtf";

	try
	{
		if (FileExists(path)) {
			re->PlainText = false;
			re->Lines->LoadFromFile(path);

			ShowMessage(re->Name + " загружен!");
		}
		else ShowMessage("Данные не найдены!");
	}catch(...) {
		ShowMessage("При загрузке RichEdit'a произошла ошибка!");
	}
}
//rtf to html
void ConvertReToHtml(TRichEdit* re, const String& filename)
{
    try
	{
		String html = ReToHtmlConverter(re);

        TStringList *out = new TStringList();
		out->Text = html;
        out->SaveToFile(filename);
        delete out;
    }
    catch (...) {
		ShowMessage("Ошибка при конвертации в HTML!");
    }
}

//get color
String ColorToHtml(TColor color)
{
    int r = GetRValue(color);
    int g = GetGValue(color);
	int b = GetBValue(color);
    return L"#" + IntToHex(r, 2) + IntToHex(g, 2) + IntToHex(b, 2);
}

//re to html converter
String ReToHtmlConverter(TRichEdit* re)
{
	String html = L"<html><body><div style=\"font-family:";
	html += re->Font->Name + L"; font-size:" + IntToStr(re->Font->Size) + L"pt;\">";

	TFontStyles currentStyle;
	TColor currentColor = clBlack;

	bool inBold = false, inItalic = false, inUnderline = false, inStrikeout = false, inColor = false;

	int len = re->Text.Length();

	for (int i = 1; i <= len; i++) {
		re->SelStart = i - 1;
        re->SelLength = 1;

		TFontStyles newStyle = re->SelAttributes->Style;
		TColor newColor = re->SelAttributes->Color;
        wchar_t c = re->Text[i];

		if (newStyle != currentStyle || newColor != currentColor)
		{
			if (inStrikeout){
				html += L"</s>";
				inStrikeout = false;
			}
			if (inUnderline){
				html += L"</u>";
				inUnderline = false;
			}
			if (inItalic){
				html += L"</i>";
				inItalic = false;
			}
			if (inBold){
				html += L"</b>";
				inBold = false;
			}
			if (inColor) {
				html += L"</span>";
				inColor = false;
			}
			if (newStyle.Contains(fsBold)) {
				html += L"<b>";
				inBold = true;
			}
			if (newStyle.Contains(fsItalic)) {
				html += L"<i>";
				inItalic = true;
			}
			if (newStyle.Contains(fsUnderline)) {
				html += L"<u>";
				inUnderline = true;
			}
			if (newStyle.Contains(fsStrikeOut)){
				html += L"<s>";
				inStrikeout = true;
			}
            if (newColor != currentColor) {
                html += L"<span style=\"color:" + ColorToHtml(newColor) + L"\">";
                inColor = true;
			}

            currentStyle = newStyle;
			currentColor = newColor;
        }

		//cpec symbols
		if (c == L'\r') continue;
		else if (c == L'\n') html += L"<br>";
		else if (c == L'<') html += L"&lt;";
		else if (c == L'>') html += L"&gt;";
		else if (c == L'&') html += L"&amp;";
		else html += c;
	}

	//closing tags
	if (inStrikeout) html += L"</s>";
	if (inUnderline) html += L"</u>";
    if (inItalic) html += L"</i>";
	if (inBold) html += L"</b>";
    if (inColor) html += L"</span>";

    html += L"</div></body></html>";
	return html;
}
