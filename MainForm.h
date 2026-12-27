//---------------------------------------------------------------------------
#ifndef MainFormH
#define MainFormH
//---------------------------------------------------------------------------
#include <ActnList.hpp>
#include <ComCtrls.hpp>
#include <ImgList.hpp>
#include <System.Actions.hpp>
#include <System.Classes.hpp>
#include <System.ImageList.hpp>
#include <ToolWin.hpp>
#include <Vcl.BaseImageCollection.hpp>
#include <Vcl.Buttons.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.ExtCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.Grids.hpp>
#include <Vcl.ImageCollection.hpp>
#include <Vcl.Menus.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.VirtualImageList.hpp>
#include <map>
#include <set>
#include "Compiler.h"
#include "EncodingDetector.h"
#include "MainGrid.h"
#include "Preference.h"
#include "Sort.h"
#include "TypeList.h"
//---------------------------------------------------------------------------
enum class TLockFileMode : int {
  None = 0,
  Edit = 1,
  Open = 2
};
//---------------------------------------------------------------------------
class TfmMain : public TForm
{
__published:	// IDE 管理のコンポーネント
  TMainMenu *MainMenu;
  TMenuItem *mnFile;
  TMenuItem *mnOpen;
  TMenuItem *mnSave;
  TMenuItem *mnN2;
  TMenuItem *mnEnd;
  TMenuItem *mnNew;
  TMenuItem *mnSaveAs;
  TOpenDialog *dlgOpen;
  TSaveDialog *dlgSave;
  TMenuItem *mnTable;
  TMenuItem *mnInsCol;
  TMenuItem *mnCutCol;
  TMenuItem *mnInsRow;
  TMenuItem *mnCutRow;
  TMenuItem *mnOption;
  TPopupMenu *PopMenu;
  TMenuItem *mnpCut;
  TMenuItem *mnpCopy;
  TMenuItem *mnpPaste;
  TMenuItem *mnpPasteInsert;
  TMenuItem *mnpSelectAll;
  TFontDialog *dlgFont;
  TMenuItem *mnEdit;
  TMenuItem *mnCut;
  TMenuItem *mnCopy;
  TMenuItem *mnPaste;
  TMenuItem *mnSelectAll;
  TMenuItem *mnpKugiri;
  TMenuItem *mnEnter;
  TMenuItem *mnConnectCell;
  TMenuItem *mnInsertCell;
  TMenuItem *mnDeleteCell;
  TMenuItem *mnDeleteCellLeft;
  TMenuItem *mnDeleteCellUp;
  TMenuItem *mnN4;
  TMenuItem *mnInsertCellRight;
  TMenuItem *mnInsertCellDown;
  TMenuItem *mnN1;
  TMenuItem *mnLetterPrint;
  TMenuItem *mnSearch;
  TMenuItem *mnFind;
  TMenuItem *mnFindNext;
  TMenuItem *mnUndo;
  TMenuItem *mnN3;
  TMenuItem *mnHelp;
  TMenuItem *mnContents;
  TMenuItem *mnAbout;
  TMenuItem *mnpInsRow;
  TMenuItem *mnpInsCol;
  TMenuItem *mnpCutRow;
  TMenuItem *mnpCutCol;
  TMenuItem *mnOpenCellFile;
  TMenuItem *mnN6;
  TMenuItem *mnPasteOption;
  TMenuItem *mnPasteNormal;
  TMenuItem *mnN7;
  TMenuItem *mnPasteOption0;
  TMenuItem *mnPasteOption1;
  TMenuItem *mnPasteOption2;
  TMenuItem *mnPasteOption3;
  TMenuItem *mnPasteOption4;
  TMenuItem *mnN8;
  TMenuItem *mnCopySum;
  TMenuItem *mnCopyAvr;
  TMenuItem *mnN9;
  TMenuItem *mnSelectRow;
  TMenuItem *mnSelectCol;
  TMenuItem *mnpNarrow;
  TMenuItem *mnpDefWidth;
  TMenuItem *mnReload;
  TMenuItem *mnKey;
  TMenuItem *mnView;
  TMenuItem *mnRefresh;
  TMenuItem *mnFont;
  TMenuItem *mnN5;
  TMenuItem *mnFixFirstRow;
  TMenuItem *mnFixFirstCol;
  TMenuItem *mnFixUpLeft;
  TMenuItem *mnUnFix;
  TMenuItem *mnN12;
  TMenuItem *mnSort;
  TMenuItem *mnCharCode;
  TMenuItem *mnSjis;
  TMenuItem *mnEuc;
  TMenuItem *mnJis;
  TMenuItem *mnUnicode;
  TMenuItem *mnUtf8;
  TMenuItem *mnN13;
  TMenuItem *mnLfcr;
  TMenuItem *mnLf;
  TMenuItem *mnCr;
  TMenuItem *mnLfInCell;
  TMenuItem *mnN17;
  TMenuItem *mnBom;
  TMenuItem *mnOpenHistory;
  TMenuItem *mnOpenHistory1;
  TMenuItem *mnOpenHistory2;
  TMenuItem *mnOpenHistory3;
  TMenuItem *mnOpenHistory4;
  TMenuItem *mnOpenHistory5;
  TMenuItem *N8;
  TMenuItem *mnOpenHistoryClear;
  TMenuItem *mnOpenHistory6;
  TMenuItem *mnOpenHistory7;
  TMenuItem *mnOpenHistory8;
  TMenuItem *mnOpenHistory9;
  TMenuItem *mnOpenHistory0;
  TMenuItem *mnUtf16be;
  TMenuItem *mnOptionDlg;
  TMenuItem *mnPrint;
  TMenuItem *mnTransChar;
  TMenuItem *mnTransChar0;
  TMenuItem *mnTransChar1;
  TMenuItem *mnTransChar2;
  TMenuItem *mnTransChar3;
  TMenuItem *mnN14;
  TMenuItem *mnHideMenuBar;
  TMenuItem *mnShowToolbar;
  TMenuItem *mnShowStatusbar;
  TMenuItem *mnAppli;
  TMenuItem *mnAppli0;
  TMenuItem *mnAppli1;
  TMenuItem *mnAppli2;
  TMenuItem *mnSequence;
  TMenuItem *mnSequenceC;
  TMenuItem *mnSequenceS;
  TMenuItem *mnRedo;
  TMenuItem *mnpSort;
  TTimer *tmAutoSaver;
  TMenuItem *mnMacro;
  TMenuItem *mnN15;
  TMenuItem *mnExport;
  TMenuItem *mnPasteFormat;
  TMenuItem *mnPasteFormatDefault;
  TMenuItem *mnpPasteFormat;
  TMenuItem *mnMacroOpenFolder;
  TMenuItem *mnMacroExecute;
  TMenuItem *N2;
  TOpenDialog *dlgOpenMacro;
  TMenuItem *mnStayOnTop;
  TMenuItem *mnTransChar4;
  TMenuItem *mnTransChar5;
  TMenuItem *N1;
  TMenuItem *N3;
  TMenuItem *mnReloadCode;
  TMenuItem *mnReloadCodeShiftJIS;
  TMenuItem *mnReloadCodeEUC;
  TMenuItem *mnReloadCodeJIS;
  TMenuItem *mnReloadCodeUnicode;
  TMenuItem *mnReloadCodeUTF8;
  TMenuItem *mnPasteOption5;
  TMenuItem *mnNewLine;
  TMenuItem *mnReloadCodeUTF16BE;
  TPopupMenu *PopMenuOpen;
  TMenuItem *mnFindBack;
  TMenuItem *mnCopyFormat;
  TMenuItem *mnCopyFormatDefault;
  TMenuItem *mnpCopyFormat;
  TMenuItem *mnCalcExpression;
  TMenuItem *mnN16;
  TMenuItem *mnMacroOpenUserFolder;
  TMenuItem *mnQuickFind;
  TStatusBar *StatusBar;
  TPopupMenu *PopMenuStatusBar;
  TPanel *MainPanel;
  TPanel *pnlSearch;
  TLabel *lblSearch;
  TComboBox *edFindText;
  TSpeedButton *btnCase;
  TSpeedButton *btnWordSearch;
  TSpeedButton *btnRegex;
  TSpeedButton *btnNext;
  TSpeedButton *btnPrevious;
  TSpeedButton *btnSearchOption;
  TSpeedButton *btnSearchCancel;
  TControlBar *CoolBar;
  TMenuItem *mnCheckUpdate;
  TMenuItem *mnMacroTerminate;
  TActionList *ActionList;
  TAction *acMacroTerminate;
  TAction *acSave;
  TAction *acUndo;
  TAction *acRedo;
  TAction *acCut;
  TAction *acCopy;
  TAction *acPaste;
  TAction *acCalcExpression;
  TAction *acFixFirstRow;
  TAction *acFixFirstCol;
  TMenuItem *mnpKugiri2;
  TMenuItem *mnCutFormat;
  TMenuItem *mnCutFormatDefault;
  TMenuItem *mnpCutFormat;
  TMenuItem *mnN10;
  TImageCollection *imcNormal;
  TVirtualImageList *imlNormal;
  TVirtualImageList *imlNormalDisabled;
  TImageCollection *imcAdditional;
  TVirtualImageList *imlAdditional;
  TImageCollection *imcNormalDark;
  TVirtualImageList *imlNormalDark;
  TVirtualImageList *imlNormalDarkDisabled;
  TImageCollection *imcAdditionalDark;
  TVirtualImageList *imlAdditionalDark;
  void __fastcall FormAfterMonitorDpiChanged(TObject *Sender, int OldDPI, int NewDPI);
  void __fastcall FormCloseQuery(TObject *Sender, bool &CanClose);
  void __fastcall FormShow(TObject *Sender);
  void __fastcall mnNewClick(TObject *Sender);
  void __fastcall mnOpenClick(TObject *Sender);
  void __fastcall mnEndClick(TObject *Sender);
  void __fastcall mnSaveAsClick(TObject *Sender);
  void __fastcall mnInsRowClick(TObject *Sender);
  void __fastcall mnCutRowClick(TObject *Sender);
  void __fastcall mnInsColClick(TObject *Sender);
  void __fastcall mnCutColClick(TObject *Sender);
  void __fastcall mnSelectAllClick(TObject *Sender);
  void __fastcall mnRefreshClick(TObject *Sender);
  void __fastcall mnFontClick(TObject *Sender);
  void __fastcall mnAboutClick(TObject *Sender);
  void __fastcall mnEnterClick(TObject *Sender);
  void __fastcall mnConnectCellClick(TObject *Sender);
  void __fastcall mnInsertCellRightClick(TObject *Sender);
  void __fastcall mnInsertCellDownClick(TObject *Sender);
  void __fastcall mnDeleteCellLeftClick(TObject *Sender);
  void __fastcall mnDeleteCellUpClick(TObject *Sender);
  void __fastcall mnLetterPrintClick(TObject *Sender);
  void __fastcall mnHelpContentsClick(TObject *Sender);
  void __fastcall mnFindClick(TObject *Sender);
  void __fastcall mnFindNextClick(TObject *Sender);
  void __fastcall sbFindClick(TObject *Sender);
  void __fastcall PopMenuPopup(TObject *Sender);
  void __fastcall mnOpenCellFileClick(TObject *Sender);
  void __fastcall mnPasteOptionsClick(TObject *Sender);
  void __fastcall mnCopySumClick(TObject *Sender);
  void __fastcall mnCopyAvrClick(TObject *Sender);
  void __fastcall mnSelectRowClick(TObject *Sender);
  void __fastcall mnSelectColClick(TObject *Sender);
  void __fastcall mnpNarrowClick(TObject *Sender);
  void __fastcall mnpDefWidthClick(TObject *Sender);
  void __fastcall mnReloadClick(TObject *Sender);
  void __fastcall mnKeyClick(TObject *Sender);
  void __fastcall mnFixUpLeftClick(TObject *Sender);
  void __fastcall mnUnFixClick(TObject *Sender);
  void __fastcall mnSortClick(TObject *Sender);
  void __fastcall sbSortClick(TObject *Sender);
  void __fastcall mnKCodeClick(TObject *Sender);
  void __fastcall mnOpenHistoryClick(TObject *Sender);
  void __fastcall mnOpenHistoryClearClick(TObject *Sender);
  void __fastcall mnOptionDlgClick(TObject *Sender);
  void __fastcall mnPrintClick(TObject *Sender);
  void __fastcall mnTransCharClick(TObject *Sender);
  void __fastcall mnHideMenuBarClick(TObject *Sender);
  void __fastcall mnShowToolbarClick(TObject *Sender);
  void __fastcall mnShowStatusbarClick(TObject *Sender);
  void __fastcall mnAppliClick(TObject *Sender);
  void __fastcall mnSequenceClick(TObject *Sender);
  void __fastcall mnSequenceCClick(TObject *Sender);
  void __fastcall mnSequenceSClick(TObject *Sender);
  void __fastcall mnpSortClick(TObject *Sender);
  void __fastcall tmAutoSaverTimer(TObject *Sender);
  void __fastcall mnMacroExecClick(TObject *Sender);
  void __fastcall mnMacroUserExecClick(TObject *Sender);
  void __fastcall mnPasteFormatDefaultClick(TObject *Sender);
  void __fastcall mnMacroOpenFolderClick(TObject *Sender);
  void __fastcall mnMacroExecuteClick(TObject *Sender);
  void __fastcall mnStayOnTopClick(TObject *Sender);
  void __fastcall mnExportClick(TObject *Sender);
  void __fastcall mnReloadCodeClick(TObject *Sender);
  void __fastcall mnNewLineClick(TObject *Sender);
  void __fastcall PopMenuOpenPopup(TObject *Sender);
  void __fastcall mnFindBackClick(TObject *Sender);
  void __fastcall mnCopyFormatDefaultClick(TObject *Sender);
  bool __fastcall FormHelp(WORD Command, int Data, bool &CallHelp);
  void __fastcall mnMacroOpenUserFolderClick(TObject *Sender);
  void __fastcall mnQuickFindClick(TObject *Sender);
  void __fastcall btnSearchCancelClick(TObject *Sender);
  void __fastcall edFindTextKeyDown(TObject *Sender, WORD &Key,
          TShiftState Shift);
  void __fastcall btnCaseClick(TObject *Sender);
  void __fastcall btnWordSearchClick(TObject *Sender);
  void __fastcall btnRegexClick(TObject *Sender);
  void __fastcall btnNextClick(TObject *Sender);
  void __fastcall btnPreviousClick(TObject *Sender);
  void __fastcall btnSearchOptionClick(TObject *Sender);
  void __fastcall CoolBarResize(TObject *Sender);
  void __fastcall mnCheckUpdateClick(TObject *Sender);
  void __fastcall acMacroTerminateExecute(TObject *Sender);
  void __fastcall acMacroTerminateUpdate(TObject *Sender);
  void __fastcall acSaveExecute(TObject *Sender);
  void __fastcall acUndoExecute(TObject *Sender);
  void __fastcall acRedoExecute(TObject *Sender);
  void __fastcall acUndoUpdate(TObject *Sender);
  void __fastcall acRedoUpdate(TObject *Sender);
  void __fastcall acCutExecute(TObject *Sender);
  void __fastcall acCopyExecute(TObject *Sender);
  void __fastcall acPasteExecute(TObject *Sender);
  void __fastcall acCutUpdate(TObject *Sender);
  void __fastcall acCopyUpdate(TObject *Sender);
  void __fastcall acPasteUpdate(TObject *Sender);
  void __fastcall mnCutFormatDefaultClick(TObject *Sender);
  void __fastcall mnMacroClick(TObject *Sender);
  void __fastcall mnCharCodeClick(TObject *Sender);
  void __fastcall mnReturnCodeClick(TObject *Sender);
  void __fastcall mnBomClick(TObject *Sender);
  void __fastcall mnpPasteInsertClick(TObject *Sender);
  void __fastcall StatusBarContextPopup(TObject *Sender, TPoint &MousePos,
          bool &Handled);
  void __fastcall StatusBarPopUpClick(TObject *Sender);
  void __fastcall acCalcExpressionExecute(TObject *Sender);
  void __fastcall acCalcExpressionUpdate(TObject *Sender);
  void __fastcall acFixFirstRowExecute(TObject *Sender);
  void __fastcall acFixFirstRowUpdate(TObject *Sender);
  void __fastcall acFixFirstColExecute(TObject *Sender);
  void __fastcall acFixFirstColUpdate(TObject *Sender);

private:    // ユーザー宣言
  TfmSort *fmSort = nullptr;
  bool StartupMacroDone;
  void ExecStartupMacro();
  void __fastcall ExecOpenMacro(System::TObject* Sender);
  void SaveFile(const TTypeOption *Format);
  std::set<String> GetCheckedMenus();
  void AddCheckedMenus(std::set<String>& checkedMenus, TMenuItem* item);
  void RestoreCheckedMenus(const std::set<String>& checkedMenus);
  void RestoreCheckedMenus(const std::set<String>& checkedMenus,
      TMenuItem* item);
  void SearchMacro(TMenuItem *Parent);
  String GetUiFileName();
  void UpdateTitle();
  String FStyle;
  void SetStyle(const String& Value);
  TTypeList FTypeList;
  void SetTypeList(const TTypeList &TypeList);
  void ReadToolBar();
  TToolButton *AddToolButton(const String& Label, const String& Name,
      const String& Action, int Left, TToolBar *ToolBar);
  TToolBar *AddToolBar(const String& Label, const String& ImageList,
      int Top, int Left);
  int FToolBarSize;
  void SetToolBarSize(int Size);

public:     // ユーザー宣言
  TMainGrid *MainGrid;
  __fastcall TfmMain(TComponent* Owner);
  bool IfModifiedThenSave();
  void Clear();
  void ReadIni();
  void WriteIni(bool PosSlide = false);
  void __fastcall UserToolBarAction(TObject *Sender);
  void __fastcall MainGridChangeModified(TObject *Sender);
  void MainGridDropFiles(const std::vector<String>& DropFileNames);
  void __fastcall MainGridKeyDown(System::TObject* Sender,
						Word &Key, Classes::TShiftState Shift);
  void __fastcall MainGridKeyUp(System::TObject* Sender,
                        Word &Key, Classes::TShiftState Shift);
  void __fastcall MainGridMouseMove(System::TObject* Sender,
                        Classes::TShiftState Shift, int X, int Y);
  void __fastcall MainGridMouseUp(System::TObject* Sender,
                        Controls::TMouseButton Button,
                        Classes::TShiftState Shift, int X, int Y);
  void __fastcall ApplicationActivate(System::TObject* Sender);
  void __fastcall ApplicationHint(TObject *Sender);

  String FileName;
  String FullPath;
  std::unique_ptr<Preference> Pref;
  TDateTime TimeStamp;
  std::vector<String> History;
  void SetHistory(const String& S);
  void SetFilter();
  String MakeId(const String& prefix, const String& caption, int i);
  void SetCutMenu(TMenuItem *Item);
  void SetCopyMenu(TMenuItem *Item);
  void SetPasteMenu(TMenuItem *Item);
  void SetGridFont(TFont *AFont);
  void UpdateQuickFindPanel();

  void MacroExec(const String& CmsFile, EncodedWriter *io);
  void MacroScriptExec(const String& cmsname, const String& script);
  TCalculatedCell GetCalculatedCell(String Str, int ACol, int ARow);
  TFormattedCell GetFormattedCell(TCalculatedCell Cell, int AX, int AY);
  void OpenFile(const String& OpenFileName, TEncoding *Encoding = nullptr,
      const TTypeOption *Format = nullptr);
  void SaveAs(const String& AFileName, const TTypeOption *Format);
  void Export(const String& filename, const String& type);
  TMenuItem *FindMenuItem(const String& name);

  TEncodingDetector EncodingDetector;
  bool MakeNewWindow;
  bool TitleFullPath;

  __property String Style = {read=FStyle, write=SetStyle};
  __property TTypeList TypeList = {read=FTypeList, write=SetTypeList};
  __property int ToolBarSize = {read=FToolBarSize, write=SetToolBarSize};

  bool BackupOnSave;
  bool BackupOnTime;
  bool BackupOnOpen;
  String BuFileNameS;
  String BuFileNameT;
  bool DelBuSSaved;
  bool DelBuSExit;
  bool DelBuT;
  int BuInterval;
  TLockFileMode LockFileMode;
  std::unique_ptr<TFileStream> LockingFile;
  bool CheckTimeStamp;
  int StopMacroCount;
  bool SortAll;
  bool SortByNumber;
  bool SortIgnoreCase;
  bool SortIgnoreZenhan;
  TSortOrder SortOrder;

  String PrintFontName;
  int PrintFontSize;
  int PrintMargin[4];
  String PrintHeader;
  int PrintHeaderPosition;
  String PrintFooter;
  int PrintFooterPosition;

  int ScreenDpi;

  TMacroContext SystemMacroContext;
  String FormatCmsFile;
  String StatusbarCmsFile;
  String ParamCmsFile;
  void UpdateStatusbar();

  struct TStatusBarPopUp {
    String Label;
    String Handler;
  };
  std::map<int, TStatusBarPopUp> StatusBarPopUp;
};
//---------------------------------------------------------------------------
extern TfmMain *fmMain;
//---------------------------------------------------------------------------
#endif
