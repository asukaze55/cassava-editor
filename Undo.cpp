//---------------------------------------------------------------------------
#pragma hdrstop
#include "Undo.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
namespace {
//---------------------------------------------------------------------------
inline void SetCount(std::vector<TUndoCommand>& list, int count)
{
  list.erase(list.begin() + count, list.end());
}
//---------------------------------------------------------------------------
wchar_t toHex(int value)
{
  return value < 10 ? (L'0' + value) : (L'a' + value - 10);
}
//---------------------------------------------------------------------------
} // namespace
//---------------------------------------------------------------------------
String EscapeMacroString(const String& str)
{
  String escaped = "";
  for (int i = 1; i <= str.Length(); i++) {
    wchar_t c = str[i];
    if (c == '\\') {
      escaped += "\\\\";
    } else if (c == '\"') {
      escaped += "\\\"";
    } else if (c == '\r') {
      continue;
    } else if (c == '\n') {
      escaped += "\\n";
    } else if (c == '\t') {
      escaped += "\\t";
    } else if (c < 32) {
      escaped += String(L"\\x") + toHex(c / 16) + toHex(c % 16);
    } else {
      escaped += c;
    }
  }
  return escaped;
}
//---------------------------------------------------------------------------
TUndoCommand::TUndoCommand(TUndoCommandType _type, const String& _undoData,
    const String& _redoData, const String& _recordedData, int _x, int _y,
    int _right, int _bottom)
    : type(_type), undoData(_undoData), redoData(_redoData),
      recordedData(_recordedData), x(_x), y(_y), right(_right), bottom(_bottom)
{}
//---------------------------------------------------------------------------
String TUndoCommand::GetUndoMacro() const
{
  if (type == TUndoCommandType::Macro) {
    return undoData;
  }
  if (right < x || bottom < y) {
    return String(L"Right = ") + right + L";\nBottom = " + bottom + L";\n";
  }
  return String(L"[") + x + L"," + y + L"] = \"" + EscapeMacroString(undoData)
      + L"\";";
}
//---------------------------------------------------------------------------
String TUndoCommand::GetRedoMacro() const
{
  if (type == TUndoCommandType::Macro) {
    return redoData;
  }
  return String(L"[") + x + L"," + y + L"] = \"" + EscapeMacroString(redoData)
      + L"\";";
}
//---------------------------------------------------------------------------
String TUndoCommand::GetRecordedMacro() const
{
  return recordedData != "" ? recordedData : GetRedoMacro();
}
//---------------------------------------------------------------------------
TUndoList::TUndoList()
    : current(0), lock(0), recording(INT_MAX), MaxCount(100) {}
//---------------------------------------------------------------------------
void TUndoList::AddMacro(const String& undoMacro, const String& redoMacro,
    const String& recordedMacro)
{
  if (lock > 0) {
    return;
  }
  SetCount(list, current);
  list.emplace_back(TUndoCommandType::Macro, undoMacro, redoMacro,
      (recording < INT_MAX) ? recordedMacro : L"");
  if (group.empty() && current >= MaxCount && recording > 0) {
    list.erase(list.begin());
    if (recording < INT_MAX) {
      recording--;
    }
  } else {
    current++;
  }
}
//---------------------------------------------------------------------------
void TUndoList::ChangeCell(int x, int y, const String& from, const String& to,
    int right, int bottom)
{
  if (lock > 0 || from == to) {
    return;
  }
  SetCount(list, current);
  if (current > 0 && recording != current
      && (group.empty() || group.back() != current)) {
    TUndoCommand* command = &list[current - 1];
    if (command->type == TUndoCommandType::SetCell && command->x == x &&
        command->y == y) {
      command->redoData = to;
      return;
    }
  }
  list.emplace_back(
      TUndoCommandType::SetCell, from, to, "", x, y, right, bottom);

  if (group.empty() && current >= MaxCount && recording > 0) {
    list.erase(list.begin());
    if (recording < INT_MAX) {
      recording--;
    }
  } else {
    current++;
  }
}
//---------------------------------------------------------------------------
bool TUndoList::CanUndo()
{
  return current > 0;
}
//---------------------------------------------------------------------------
TUndoCommand* TUndoList::Undo()
{
  while (current > 0) {
    TUndoCommand* command = &list[--current];
    if (command->type == TUndoCommandType::SetCell || command->undoData != "") {
      return command;
    }
  }
  return nullptr;
}
//---------------------------------------------------------------------------
bool TUndoList::CanRedo()
{
  return current < list.size();
}
//---------------------------------------------------------------------------
TUndoCommand* TUndoList::Redo()
{
  while (current < list.size()) {
    TUndoCommand* command = &list[current++];
    if (command->type == TUndoCommandType::SetCell || command->redoData != "") {
      return command;
    }
  }
  return nullptr;
}
//---------------------------------------------------------------------------
void TUndoList::Clear()
{
  list.clear();
  current = 0;
}
//---------------------------------------------------------------------------
String TUndoList::GetUndoMacro(int from) const
{
  if (from >= current) {
    return "";
  }
  String macro = list[current - 1].GetUndoMacro();
  for (int i = current - 2; i >= from; i--) {
    macro += "\n" + list[i].GetUndoMacro();
  }
  return macro;
}
//---------------------------------------------------------------------------
String TUndoList::GetRedoMacro(int from) const
{
  if (from >= current) {
    return "";
  }
  String macro = list[from].GetRedoMacro();
  for (int i = from + 1; i < current; i++) {
    macro += list[i].GetRedoMacro();
  }
  return macro;
}
//---------------------------------------------------------------------------
String TUndoList::GetRecordedMacro(int from) const
{
  if (from >= current) {
    return "";
  }
  String macro = list[from].GetRecordedMacro();
  for (int i = from + 1; i < current; i++) {
    macro += "\n" + list[i].GetRecordedMacro();
  }
  return macro;
}
//---------------------------------------------------------------------------
void TUndoList::StartMacroRecording()
{
  recording = current;
}
//---------------------------------------------------------------------------
void TUndoList::StopMacroRecording()
{
  recording = INT_MAX;
}
//---------------------------------------------------------------------------
String TUndoList::GetRecordedMacro() const
{
  return GetRecordedMacro(recording);
}
//---------------------------------------------------------------------------
void TUndoList::Lock()
{
  lock++;
}
//---------------------------------------------------------------------------
void TUndoList::Unlock()
{
  lock--;
}
//---------------------------------------------------------------------------
void TUndoList::Push()
{
  group.push_back(current);
}
//---------------------------------------------------------------------------
void TUndoList::Pop()
{
  int prev = group.back();
  Pop(GetRedoMacro(prev),
      GetRecordedMacro(recording > prev ? recording : prev));
}
//---------------------------------------------------------------------------
void TUndoList::Pop(const String& redoAndRecordedMacro)
{
  Pop(redoAndRecordedMacro, redoAndRecordedMacro);
}
//---------------------------------------------------------------------------
void TUndoList::Pop(const String& redoMacro, const String& recordedMacro)
{
  int prev = group.back();
  group.pop_back();

  String undoMacro = GetUndoMacro(prev);
  if (recording > prev && recording < INT_MAX) {
    recording = prev;
  }
  if (prev >= current && (recording == INT_MAX || recordedMacro == "")) {
    return;
  }
  current = prev;
  AddMacro(undoMacro, redoMacro, recordedMacro);
}
//---------------------------------------------------------------------------
void TUndoList::PopWithRecordedMacro(const String& recordedMacro)
{
  Pop(GetRedoMacro(group.back()), recordedMacro);
}
//---------------------------------------------------------------------------
