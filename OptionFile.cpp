//---------------------------------------------------------------------------
#include <vcl.h>
#include "MainForm.h"
#pragma hdrstop

#include <registry.hpp>

#include "OptionFile.h"
#include "OptionLaunch.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
//---------------------------------------------------------------------------
__fastcall TfrOptionFile::TfrOptionFile(TComponent* Owner)
    : TFrame(Owner)
{
}
//---------------------------------------------------------------------------
void TfrOptionFile::RestoreFromMainForm()
{
  cbCheckKanji->Checked = fmMain->EncodingDetector.Enabled;
  if (fmMain->EncodingDetector.DefaultEncoding->CodePage == CODE_PAGE_SJIS) {
    cbDefaultEncoding->ItemIndex = 2;
  } else if (fmMain->EncodingDetector.DefaultUseBom) {
    cbDefaultEncoding->ItemIndex = 1;
  } else {
    cbDefaultEncoding->ItemIndex = 0;
  }
  TLineSeparators lineSeparators =
      fmMain->EncodingDetector.DefaultLineSeparators;
  if (lineSeparators.Code == TLineSeparator::CrLf &&
      lineSeparators.InCellCode == TLineSeparator::Lf) {
    cbDefaultLineSeparators->ItemIndex = 3;
  } else if (lineSeparators.Code == TLineSeparator::Cr) {
    cbDefaultLineSeparators->ItemIndex = 2;
  } else if (lineSeparators.Code == TLineSeparator::Lf) {
    cbDefaultLineSeparators->ItemIndex = 1;
  } else {
    cbDefaultLineSeparators->ItemIndex = 0;
  }
  cbNewWindow->Checked = fmMain->MakeNewWindow;
  cbTitleFullPath->Checked = fmMain->TitleFullPath;
  cbLockFile->ItemIndex = static_cast<int>(fmMain->LockFileMode);
  cbCheckTimeStamp->Checked = fmMain->CheckTimeStamp;
}
//---------------------------------------------------------------------------
void TfrOptionFile::StoreToMainForm()
{
  fmMain->EncodingDetector.Enabled = cbCheckKanji->Checked;
  fmMain->EncodingDetector.DefaultEncoding = (cbDefaultEncoding->ItemIndex == 2)
      ? TEncoding::GetEncoding(CODE_PAGE_SJIS) : TEncoding::UTF8;
  fmMain->EncodingDetector.DefaultUseBom = (cbDefaultEncoding->ItemIndex == 1);
  switch (cbDefaultLineSeparators->ItemIndex) {
    case 0:
      fmMain->EncodingDetector.DefaultLineSeparators.Code =
          TLineSeparator::CrLf;
      fmMain->EncodingDetector.DefaultLineSeparators.InCellCode =
          TLineSeparator::CrLf;
      break;
    case 1:
      fmMain->EncodingDetector.DefaultLineSeparators.Code = TLineSeparator::Lf;
      fmMain->EncodingDetector.DefaultLineSeparators.InCellCode =
          TLineSeparator::Lf;
      break;
    case 2:
      fmMain->EncodingDetector.DefaultLineSeparators.Code = TLineSeparator::Cr;
      fmMain->EncodingDetector.DefaultLineSeparators.InCellCode =
          TLineSeparator::Cr;
      break;
    case 3:
      fmMain->EncodingDetector.DefaultLineSeparators.Code =
          TLineSeparator::CrLf;
      fmMain->EncodingDetector.DefaultLineSeparators.InCellCode =
          TLineSeparator::Lf;
      break;
  }
  fmMain->MakeNewWindow = cbNewWindow->Checked;
  fmMain->TitleFullPath = cbTitleFullPath->Checked;
  fmMain->LockFileMode = static_cast<TLockFileMode>(cbLockFile->ItemIndex);
  fmMain->CheckTimeStamp = cbCheckTimeStamp->Checked;
}
//---------------------------------------------------------------------------
