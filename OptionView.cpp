//---------------------------------------------------------------------------
#include <vcl.h>
#include "MainForm.h"
#pragma hdrstop

#include "Option.h"
#include "OptionView.h"
#include "OptionColor.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//---------------------------------------------------------------------------
__fastcall TfrOptionView::TfrOptionView(TfmOption* Owner)
    : TFrame(Owner), fmOption(Owner)
{
}
//---------------------------------------------------------------------------
void TfrOptionView::RestoreFromMainForm()
{
  stFont->Font = fmMain->MainGrid->Font;
  stFont->Color = fmMain->MainGrid->Color;
  stFont->Caption = stFont->Font->Name + " (" + stFont->Font->Size + ")";
  udTBMargin->Position = fmMain->MainGrid->TBMargin;
  udLRMargin->Position = fmMain->MainGrid->LRMargin;
  udCellLineMargin->Position = fmMain->MainGrid->CellLineMargin;

  cbWordWrap->Checked = fmMain->MainGrid->WordWrap;
  cbNumAlignRight->Checked =
      (fmMain->MainGrid->TextAlignment == TTextAlignment::NumRight);
  cbNum3->Checked = (fmMain->MainGrid->NumberComma != 0);
  int decimalDigits = fmMain->MainGrid->DecimalDigits;
  cbOmitDecimal->Checked = (decimalDigits >= 0);
  udOmitDigits->Position = (decimalDigits >= 0 ? decimalDigits : 2);

  cbCompactColWidth->Checked = fmMain->MainGrid->CompactColWidth;
  cbCalcWidthForAllRow->Checked = fmMain->MainGrid->CalcWidthForAllRow;
  edMaxRowHeightLines->Text = fmMain->MainGrid->MaxRowHeightLines;

  udToolBarSize->Position = fmMain->ToolBarSize;

  cbShowToolTipForLongCell->Checked = fmMain->MainGrid->ShowToolTipForLongCell;
  udHintPause->Position = Application->HintPause;
  udHintHidePause->Position = Application->HintHidePause;
}
//---------------------------------------------------------------------------
void TfrOptionView::StoreToMainForm()
{
  fmMain->SetGridFont(stFont->Font);

  fmMain->MainGrid->TBMargin = udTBMargin->Position;
  fmMain->MainGrid->LRMargin = udLRMargin->Position;
  fmMain->MainGrid->CellLineMargin = udCellLineMargin->Position;

  fmMain->MainGrid->WordWrap = cbWordWrap->Checked;
  fmMain->MainGrid->TextAlignment = (cbNumAlignRight->Checked
      ? TTextAlignment::NumRight : TTextAlignment::Left);
  fmMain->MainGrid->NumberComma = (cbNum3->Checked ? 3 : 0);
  fmMain->MainGrid->DecimalDigits = (cbOmitDecimal->Checked
      ? udOmitDigits->Position : -1);

  fmMain->MainGrid->CompactColWidth = cbCompactColWidth->Checked;
  fmMain->MainGrid->CalcWidthForAllRow = cbCalcWidthForAllRow->Checked;
  fmMain->MainGrid->MaxRowHeightLines = edMaxRowHeightLines->Text.ToDouble();

  fmMain->ToolBarSize = udToolBarSize->Position;

  fmMain->MainGrid->ShowToolTipForLongCell = cbShowToolTipForLongCell->Checked;
  Application->HintPause = udHintPause->Position;
  Application->HintHidePause = udHintHidePause->Position;
}
//---------------------------------------------------------------------------
void __fastcall TfrOptionView::btnFontClick(TObject *Sender)
{
  std::unique_ptr<TFontDialog> dlgFont = std::make_unique<TFontDialog>(nullptr);
  dlgFont->Font = stFont->Font;
  if (dlgFont->Execute(Handle)) {
    stFont->Font = dlgFont->Font;
    stFont->Caption = stFont->Font->Name + " (" + stFont->Font->Size + ")";
    fmOption->frOptionColor->cbFgColor->Selected = stFont->Font->Color;
  }
}
//---------------------------------------------------------------------------

