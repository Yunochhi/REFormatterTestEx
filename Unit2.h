//---------------------------------------------------------------------------

#ifndef Unit2H
#define Unit2H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Buttons.hpp>
//---------------------------------------------------------------------------
class TForm2 : public TForm
{
__published:	// IDE-managed Components
	TRichEdit *RichEdit1;
	TRichEdit *RichEdit2;
	TButton *SaveBtn1;
	TButton *LoadBtn1;
	TButton *LoadBtn2;
	TBitBtn *SaveBtn2;
	void __fastcall SaveBtn1Click(TObject *Sender);
	void __fastcall LoadBtn1Click(TObject *Sender);
	void __fastcall LoadBtn2Click(TObject *Sender);
	void __fastcall RichEdit1Change(TObject *Sender);
	void __fastcall RichEdit2Change(TObject *Sender);
	void __fastcall SaveBtn2Click(TObject *Sender);
private:	// User declarations
public:		// User declarations
	__fastcall TForm2(TComponent* Owner);
};
//---------------------------------------------------------------------------
extern PACKAGE TForm2 *Form2;
//---------------------------------------------------------------------------
#endif
