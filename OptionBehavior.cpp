//---------------------------------------------------------------------------
#include <vcl.h>
#include "MainForm.h"
#pragma hdrstop

#include "OptionBehavior.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//---------------------------------------------------------------------------
__fastcall TfrOptionBehavior::TfrOptionBehavior(TComponent* Owner)
	: TFrame(Owner)
{
}
//---------------------------------------------------------------------------
void TfrOptionBehavior::RestoreFromMainForm()
{
  cbDragMove->ItemIndex = static_cast<int>(fmMain->MainGrid->DragBehavior);
  cbEnterMove->ItemIndex = static_cast<int>(fmMain->MainGrid->EnterMove);
  cbLeftArrowInCell->Checked = fmMain->MainGrid->LeftArrowInCell;
  cbAlwaysShowEditor->Checked = fmMain->MainGrid->AlwaysShowEditor;
  cbSortAll->Checked = fmMain->SortAll;

  cbWheelMoveCursol->ItemIndex = fmMain->MainGrid->WheelMoveCursol;
  udWheelScrollStep->Position = fmMain->MainGrid->WheelScrollStep;

  cbStopMacro->Checked = (fmMain->StopMacroCount > 0);
  seStopMacroCount->Text =
      String(cbStopMacro->Checked ? fmMain->StopMacroCount : 100000);
  seStopMacroCount->Enabled = cbStopMacro->Checked;
  udUndoCount->Position = fmMain->MainGrid->UndoList->MaxCount;
}
//---------------------------------------------------------------------------
void TfrOptionBehavior::StoreToMainForm()
{
  fmMain->MainGrid->DragBehavior =
      static_cast<TDragBehavior>(cbDragMove->ItemIndex);
  fmMain->MainGrid->EnterMove = static_cast<TEnterMove>(cbEnterMove->ItemIndex);
  fmMain->MainGrid->LeftArrowInCell = cbLeftArrowInCell->Checked;
  fmMain->MainGrid->AlwaysShowEditor = cbAlwaysShowEditor->Checked;
  fmMain->SortAll = cbSortAll->Checked;

  fmMain->MainGrid->WheelMoveCursol = cbWheelMoveCursol->ItemIndex;
  fmMain->MainGrid->WheelScrollStep = udWheelScrollStep->Position;

  if(cbStopMacro->Checked){
    fmMain->StopMacroCount = seStopMacroCount->Text.ToIntDef(0);
  }else{
    fmMain->StopMacroCount = 0;
  }

  fmMain->MainGrid->UndoList->MaxCount = udUndoCount->Position;
}
//---------------------------------------------------------------------------
void __fastcall TfrOptionBehavior::cbStopMacroClick(TObject *Sender)
{
  seStopMacroCount->Enabled = cbStopMacro->Checked;
}
//---------------------------------------------------------------------------

void __fastcall TfrOptionBehavior::cbStopMacroKeyUpDown(TObject *Sender,
      WORD &Key, TShiftState Shift)
{
  seStopMacroCount->Enabled = cbStopMacro->Checked;
}
//---------------------------------------------------------------------------
void __fastcall TfrOptionBehavior::cbStopMacroKeyPress(TObject *Sender,
    wchar_t &Key)
{
  seStopMacroCount->Enabled = cbStopMacro->Checked;
}
//---------------------------------------------------------------------------

