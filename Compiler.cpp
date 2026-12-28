//---------------------------------------------------------------------------
#include <vcl.h>
#include "MainForm.h"
#pragma hdrstop

#include <deque>
#include <map>
#include <vector>

#include "Compiler.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
//---------------------------------------------------------------------------
namespace {
//---------------------------------------------------------------------------
enum class TType {
  Integer, Double, String, Func, Var, Ope, RegExp, Structure
};
//---------------------------------------------------------------------------
constexpr int prElement = 100;
constexpr int prEOF = -1;
//---------------------------------------------------------------------------
TMacroOperator ToOperator(const String& str) {
  if (str == "++") {
    return TMacroOperator::Inc;
  } else if(str == "--") {
    return TMacroOperator::Dec;
  } else if(str == "==") {
    return TMacroOperator::Eq;
  } else if(str == "+=") {
    return TMacroOperator::Add;
  } else if(str == "-=") {
    return TMacroOperator::Subtract;
  } else if(str == "*=") {
    return TMacroOperator::Multiply;
  } else if(str == "/=") {
    return TMacroOperator::Divide;
  } else if(str == "!=") {
    return TMacroOperator::NEq;
  } else if(str == "<=" || str == "=<") {
    return TMacroOperator::LEq;
  } else if(str == ">=" || str == "=>") {
    return TMacroOperator::GEq;
  } else if(str == "&&") {
    return static_cast<TMacroOperator>('&');
  } else if(str == "||") {
    return static_cast<TMacroOperator>('|');
  } else if(str == "in") {
    return TMacroOperator::In;
  }
  return TMacroOperator::Unknown;
}
//---------------------------------------------------------------------------
class CMCElement{
public:
  String str;
  int pri;
  TType type;
  int jump;

  explicit CMCElement(const String& s);
  explicit CMCElement(const String& s, int p, TType t, int j = 0)
      : str(s), pri(p), type(t), jump(j) {}
  explicit CMCElement(TMacroOperator op, int p)
      : str(static_cast<char>(op)), pri(p), type(TType::Ope), jump(0) {}

  bool iseof() const { return(pri == prEOF); }
  bool isSystemVar() const {
    if (type != TType::Var) { return false; }
    return AnsiPos("/" + str + "/",
        "/Col/Row/Right/Bottom/SelLeft/SelTop/SelRight/SelBottom/") > 0;
  }
};
//---------------------------------------------------------------------------
static const CMCElement CMCEOF = CMCElement("", prEOF, TType::Structure, 0);
//---------------------------------------------------------------------------
CMCElement::CMCElement(const String& s) {
  str = s; pri = prElement; type = TType::Var; jump = 0;
  if (s == ";") {
    pri = 0; type = TType::Structure;
  } else if (s == ",") {
    pri = 2; type = TType::Structure;
  } else if (s == "(" || s == ")" || s == "{" || s == "}") {
    pri = 1; type = TType::Structure;
  } else if (s == "[" || s == "]") {
    pri = 60; type = TType::Structure;
  } else if (s == "." || s == "::") {
    pri = 60; type = TType::Ope;
  } else if (s == "++" || s == "--" || s == "!") {
    pri = 50; type = TType::Ope;
  } else if (s == "^") {
    pri = 40; type = TType::Ope;
  } else if (s == "*" || s == "/" || s == "%") {
    pri = 30; type = TType::Ope;
  } else if (s == "+" || s == "-") {
    pri = 20; type = TType::Ope;
  } else if (s == "<" || s == ">" || s == "<=" || s == ">=" || s == "=>") {
    pri = 17; type = TType::Ope;
  } else if (s == "==" || s == "!=") {
    pri = 15; type = TType::Ope;
  } else if (s == "&&" || s == "&") {
    pri = 13; type = TType::Ope;
  } else if (s == "||" || s == "|") {
    pri = 12; type = TType::Ope;
  } else if (s == "?") {
    pri = 11; type = TType::Ope;
  } else if (s == "=" || s == ":" || (s.Length() == 2 && s[2] == '=')) {
    pri = 10; type = TType::Ope;
  } else if (s.Length() > 0 && s[1] == '.') {
    type = TType::Double;
  } else if (s.Length() > 0 && s[1] >= '0' && s[1] <= '9') {
    type = (s.Pos(".") > 0) ? TType::Double : TType::Integer;
  }
}
//---------------------------------------------------------------------------
}  // namespace
//---------------------------------------------------------------------------
double TByteVector::ReadDouble(size_t& Index) const {
  double result;
  std::memcpy(&result, Data.data() + Index, sizeof(double));
  Index += sizeof(double);
  return result;
}
//---------------------------------------------------------------------------
int TByteVector::ReadInteger(size_t& Index) const {
  int result;
  std::memcpy(&result, Data.data() + Index, sizeof(int));
  Index += sizeof(int);
  return result;
}
//---------------------------------------------------------------------------
String TByteVector::ReadString(size_t& Index) const {
  int length = ReadInteger(Index);
  if (length == 0) {
    return "";
  }
  String value;
  value.SetLength(length);
  int size = length * sizeof(wchar_t);
  std::memcpy(value.c_str(), Data.data() + Index, size);
  Index += size;
  return value;
}
//---------------------------------------------------------------------------
void TByteVector::Write(const TByteVector& Bytes) {
  int p = Data.size();
  Data.resize(Data.size() + Bytes.Data.size());
  std::memcpy(Data.data() + p, Bytes.Data.data(), Bytes.Data.size());
}
//---------------------------------------------------------------------------
void TByteVector::WriteDouble(double Value) {
  int p = Data.size();
  Data.resize(Data.size() + sizeof(double));
  std::memcpy(Data.data() + p, &Value, sizeof(double));
}
//---------------------------------------------------------------------------
void TByteVector::WriteInteger(int Value) {
  int p = Data.size();
  Data.resize(Data.size() + sizeof(int));
  std::memcpy(Data.data() + p, &Value, sizeof(int));
}
//---------------------------------------------------------------------------
void TByteVector::WriteString(const String& Value) {
  int length = Value.Length();
  int size = length * sizeof(wchar_t);
  int p = Data.size();
  Data.resize(Data.size() + sizeof(int) + size);
  std::memcpy(Data.data() + p, &length, sizeof(int));
  std::memcpy(Data.data() + p + sizeof(int), Value.c_str(), size);
}
//---------------------------------------------------------------------------
class CMCException{
public:
  String Message;
  CMCException(const String& Mes) : Message(Mes) {}
};
//---------------------------------------------------------------------------
class TTokenizer {
  String source;
  int pos;
  bool Read(wchar_t *c);
  wchar_t ReadHex();
  wchar_t Peek() const;
  CMCElement last;
  std::deque<CMCElement> elements;
  CMCElement GetR();
public:
  int x, y;
  TTokenizer(const String& src) :
      source(src), pos(0), last(CMCEOF), elements(), x(0), y(1) {}
  String GetString(wchar_t EOS);
  String GetRegExp();
  CMCElement Get();
  CMCElement GetNext(size_t index = 0);
};
//---------------------------------------------------------------------------
bool TTokenizer::Read(wchar_t *c)
{
  if (pos >= source.Length()) {
    *c = '\0';
    return false;
  }
  *c = source[++pos];
  if (*c == '\n') {
    y++;
    x = 0;
  } else {
    x++;
  }
  return true;
}
//---------------------------------------------------------------------------
wchar_t TTokenizer::ReadHex()
{
  wchar_t c;
  Read(&c);
  if (c >= '0' && c <= '9') {
    return c - '0';
  } else if (c >= 'A' && c <= 'F') {
    return (c - 'A') + 10;
  } else if (c >= 'a' && c <= 'f') {
    return (c - 'a') + 10;
  }
  throw CMCException(String(L"エスケープシーケンス が不正です：") + c);
}
//---------------------------------------------------------------------------
wchar_t TTokenizer::Peek() const
{
  if (pos >= source.Length()) {
    return '\0';
  }
  return source[pos + 1];
}
//---------------------------------------------------------------------------
String TTokenizer::GetString(wchar_t EOS)
{
  String s = "";
  AnsiString ansiStr = "";
  wchar_t c;
  while (Read(&c)) {
    if (c == EOS) {
      return s + ansiStr;
    } else if (c == '\n') {
      throw CMCException(L"文字列定数が終了していません。");
    } else if (c == '\\') {
      Read(&c);
      if (c == 'n') {
        c = '\n';
      } else if (c == 'r') {
        c = '\r';
      } else if (c == 't') {
        c = '\t';
      } else if (c == 'u') {
        c = ReadHex() * 4096 + ReadHex() * 256 + ReadHex() * 16 + ReadHex();
      } else if (c == 'x') {
        ansiStr += static_cast<char>(ReadHex() * 16 + ReadHex());
        continue;
      }
    }
    if (ansiStr != "") {
      s += ansiStr;
      ansiStr = "";
    }
    s += c;
  }
  throw CMCException(L"文字列定数が終了していません。");
}
//---------------------------------------------------------------------------
String TTokenizer::GetRegExp()
{
  String s = "/";
  wchar_t c;
  while (true) {
    if (!Read(&c) || c == '\n') {
      throw CMCException(L"正規表現リテラルが終了していません。");
    }
    if (c == '/') {
      break;
    } else if (c == '\\' && Peek() == '/') {
      Read(&c);
    }
    s += c;
  }
  s += "/";
  while (Peek() == 'g' || Peek() == 'i') {
    Read(&c);
    s += c;
  }
  return s;
}
//---------------------------------------------------------------------------
inline bool IsNumChar(wchar_t c) { return (c >= '0' && c <= '9'); }
inline bool IsNumCharOrDot(wchar_t c) { return IsNumChar(c) || c == '.'; }
inline bool IsAlphaChar(wchar_t c) {
  return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_');
}
inline bool IsAlphaNumChar(wchar_t c) {
  return IsAlphaChar(c) || IsNumChar(c);
}
inline bool IsUnaryOpeExpected(const CMCElement& last) {
  return last.type == TType::Ope ||
      (last.type == TType::Structure && last.str != ")" && last.str != "]") ||
      (last.type == TType::Func && last.str == "return");
}
inline bool IsVarDeclaration(const CMCElement& e, const CMCElement& next) {
  return e.type == TType::Var &&
      (e.str == "const" || e.str == "let" || e.str == "var") &&
      next.type == TType::Var;
}
//---------------------------------------------------------------------------
CMCElement TTokenizer::GetR()
{
  wchar_t c;
  do {
    if (!Read(&c)) {
      return CMCEOF;
    }
  } while (c <= ' ' || c == u'　' || c == L'\ufeff');

  if (c == '$' || c == '#' || c == '@' || c >= '~') {
    throw CMCException(String(L"不正な文字です：") + c);
  }

  if (c == '\"' || c == '\'') {
    return CMCElement(GetString(c), prElement, TType::String);
  }
  bool isUnaryOpeExpected = IsUnaryOpeExpected(elements.size() == 0 ?
                                               last : elements.back());
  if (IsNumChar(c) || (c == '.' && isUnaryOpeExpected)) {
    bool IsDouble = (c == '.');
    String s = c;
    while (IsNumCharOrDot(Peek())) {
      Read(&c);
      s += c;
      if (c == '.') IsDouble = true;
    }
    if (s == "...") {
      return CMCElement(s, prElement, TType::Ope);
    }
    return CMCElement(s, prElement, IsDouble ? TType::Double : TType::Integer);
  }
  if (IsAlphaChar(c)) {
    String s = c;
    while (IsAlphaNumChar(Peek())) {
      Read(&c);
      s += c;
    }
    while (Peek() <= ' ') {
      if (!Read(&c)) { break; }
    }
    if (s == "function" || s == "return") {
      return CMCElement(s, prElement, TType::Func);
    } else if (s == "in" && !isUnaryOpeExpected) {
      return CMCElement(TMacroOperator::In, 17);
    }
    return CMCElement(s, prElement, (Peek() == '(') ? TType::Func : TType::Var);
  }

  String s1 = c;
  String s2 = s1 + Peek();
  if (s2 == "//") {
    while (Read(&c)) {
      if (c == '\n' || c == '\r') { return GetR(); }
    }
    return CMCEOF;
  }
  if (s2 == "/*") {
    wchar_t c1;
    Read(&c1); // *
    Read(&c1); // First char in the comment
    while (Read(&c)) {
      if (c1 == '*' && c == '/') { return GetR(); }
      c1 = c;
    }
    return CMCEOF;
  }

  CMCElement elm = CMCElement(s1);
  if (s2 == "==" || s2 == "!=" || s2 == "<=" || s2 == ">=" || s2 == "=>" ||
      s2 == "++" || s2 == "--" || s2 == "&&" || s2 == "||" || s2 == "::" ||
      s2 == "+=" || s2 == "-=" || s2 == "*=" || s2 == "/=") {
    Read(&c);
    elm = CMCElement(s2);
  }
  if (elm.type == TType::Structure) {
    return elm;
  }
  if (isUnaryOpeExpected) {
    if (s1 == "!" || s2 == "++" || s2 == "--" || s2 == "::") {
      return elm;
    } else if (s1 == "-") {
      return CMCElement(TMacroOperator::Minus, 50);
    } else if (s1 == "+") {
      return GetR();
    } else if (s1 == "/") {
      return CMCElement(GetRegExp(), prElement, TType::RegExp);
    } else {
      throw CMCException(L"演算子の位置が不正です：" + elm.str);
    }
  }
  return elm;
}
//---------------------------------------------------------------------------
CMCElement TTokenizer::Get() {
  if (elements.size() == 0) {
    last = GetR();
  } else {
    last = elements.front();
    elements.pop_front();
  }

  if (last.type != TType::Var) {
    return last;
  }

  if (last.str.LowerCase() == "true") {
    last = CMCElement("1", prElement, TType::Integer);
  } else if (last.str.LowerCase() == "false" ||
      last.str.LowerCase() == "null") {
    last = CMCElement("0", prElement, TType::Integer);
  } else if (last.str == "MB_ABORTRETRYIGNORE") {
    last = CMCElement(MB_ABORTRETRYIGNORE, prElement, TType::Integer);
  } else if (last.str == "MB_OK") {
    last = CMCElement(MB_OK, prElement, TType::Integer);
  } else if (last.str == "MB_OKCANCEL") {
    last = CMCElement(MB_OKCANCEL, prElement, TType::Integer);
  } else if (last.str == "MB_RETRYCANCEL") {
    last = CMCElement(MB_RETRYCANCEL, prElement, TType::Integer);
  } else if (last.str == "MB_YESNO") {
    last = CMCElement(MB_YESNO, prElement, TType::Integer);
  } else if (last.str == "MB_YESNOCANCEL") {
    last = CMCElement(MB_YESNOCANCEL, prElement, TType::Integer);
  } else if (last.str == "IDABORT") {
    last = CMCElement(IDABORT, prElement, TType::Integer);
  } else if (last.str == "IDCANCEL") {
    last = CMCElement(IDCANCEL, prElement, TType::Integer);
  } else if (last.str == "IDIGNORE") {
    last = CMCElement(IDIGNORE, prElement, TType::Integer);
  } else if (last.str == "IDNO") {
    last = CMCElement(IDNO, prElement, TType::Integer);
  } else if (last.str == "IDOK") {
    last = CMCElement(IDOK, prElement, TType::Integer);
  } else if (last.str == "IDRETRY") {
    last = CMCElement(IDRETRY, prElement, TType::Integer);
  } else if (last.str == "IDYES") {
    last = CMCElement(IDYES, prElement, TType::Integer);
  }

  return last;
}
//---------------------------------------------------------------------------
CMCElement TTokenizer::GetNext(size_t index) {
  while (elements.size() <= index) {
    elements.push_back(GetR());
  }
  return elements.at(index);
}
//---------------------------------------------------------------------------
enum class TFunctionType { Function, Method, Lambda };
//---------------------------------------------------------------------------
class TCompiler {
private:
  bool Fail;
  std::unique_ptr<TTokenizer> lex;
  TByteVector fout;
  String InName;
  std::map<String, String> ImportedFunctions;
  TMacroContext *Context;
  std::set<String> Variables;
  std::set<String> Constants;
  std::set<String> CapturableVariables;
  std::set<String> CapturedVariables;
  std::vector<size_t> *Breaks;
  std::vector<size_t> *Continues;
  int DummyIdentifier;

  void Output(CMCElement e);
  void Output(const String& str, TType type);
  void OutputInteger(int value);
  void OutputOperator(TMacroOperator op);
  int OutputPositionPlaceholder();
  void FillPositionPlaceholder(int placeholder);
  void FillPositionPlaceholders(const std::vector<size_t>& placeholders,
                                int position);
  void Push(CMCElement e, std::deque<CMCElement> *L);
  void PushAll(std::deque<CMCElement> *L);
  void GetIf();
  void GetWhile();
  void GetFor();
  void GetLegacyFor();
  String GetFunction(TFunctionType functionType, const String& paramName = "");
  void GetReturn(char EOS);
  void GetLambda(const String& paramName = "");
  void GetCell();
  String GetObject();
  void GetObjectKey();
  void GetClass();
  void GetImport();
  bool GetValues(char EOS, char *paramCount = nullptr);
  bool GetSentence(char EOS, bool allowBlock = true,
      char *paramCount = nullptr);
  void GetBlock();
  String MaybeAddLibToLibName(const String& libName);

  bool IsKnownVariable(const CMCElement& e) const {
    return e.type == TType::Var &&
        (e.isSystemVar() || Variables.count(e.str) > 0 ||
         CapturableVariables.count(e.str) > 0);
  }

public:
  std::vector<String> import;

  bool Compile(const String& source, const String& filePath,
      const String& libName, bool showMessage);
  TCompiler(TMacroContext *context) : Context(context), Breaks(nullptr),
      Continues(nullptr), DummyIdentifier(0) {}
};
//---------------------------------------------------------------------------
void TCompiler::GetIf()
{
  lex->Get(); // '('
  GetValues(')');
  int bp1fr = OutputPositionPlaceholder();
  OutputOperator(TMacroOperator::IfThen);
  GetSentence(';');

  if (lex->GetNext().str == "else") {
    lex->Get(); // else
    int bp2fr = OutputPositionPlaceholder();
    OutputOperator(TMacroOperator::Goto);
    FillPositionPlaceholder(bp1fr);
    GetSentence(';');
    FillPositionPlaceholder(bp2fr);
  } else {
    FillPositionPlaceholder(bp1fr);
  }
}
//---------------------------------------------------------------------------
void TCompiler::GetWhile()
{
  std::vector<size_t> *originalBreaks = Breaks;
  std::vector<size_t> breaks;
  Breaks = &breaks;

  std::vector<size_t> *originalContinues = Continues;
  std::vector<size_t> continues;
  Continues = &continues;

  lex->Get(); // '('
  int bp1to = fout.Size();
  GetValues(')');
  breaks.push_back(OutputPositionPlaceholder());
  OutputOperator(TMacroOperator::IfThen);
  GetSentence(';');
  OutputInteger(bp1to);
  OutputOperator(TMacroOperator::Goto);

  FillPositionPlaceholders(breaks, fout.Size());
  Breaks = originalBreaks;

  FillPositionPlaceholders(continues, bp1to);
  Continues = originalContinues;
}
//---------------------------------------------------------------------------
void TCompiler::GetFor()
{
  std::vector<size_t> *originalBreaks = Breaks;
  std::vector<size_t> breaks;
  Breaks = &breaks;

  std::vector<size_t> *originalContinues = Continues;
  std::vector<size_t> continues;
  Continues = &continues;

  lex->Get(); // '('
  int continuePosition;

  if (IsVarDeclaration(lex->GetNext(0), lex->GetNext(1)) &&
      lex->GetNext(2).type == TType::Var && lex->GetNext(2).str == "of") {
    lex->Get();
  }
  if (lex->GetNext(0).type == TType::Var &&
      lex->GetNext(1).type == TType::Var && lex->GetNext(1).str == "of") {
    CMCElement var = lex->Get();
    if (!IsKnownVariable(var)) {
      Variables.insert(var.str);
    }
    lex->Get(); // of

    String collection = ++DummyIdentifier;
    Output(collection, TType::Var);
    GetValues(')');
    Output("=", TType::Ope);

    String index = ++DummyIdentifier;
    Output(index, TType::Var);
    OutputInteger(0);
    Output("=", TType::Ope);
    int nextPosition = fout.Size();

    Output(index, TType::Var);
    Output(collection, TType::Var);
    Output("length", TType::String);
    Output(".", TType::Ope);
    Output("<", TType::Ope);
    breaks.push_back(OutputPositionPlaceholder());
    OutputOperator(TMacroOperator::IfThen);

    Output(var);
    Output(collection, TType::Var);
    Output(index, TType::Var);
    Output(".", TType::Ope);
    Output("=", TType::Ope);
    GetSentence(';'); // Loop body
    continuePosition = fout.Size();

    Output(index, TType::Var);
    OutputOperator(TMacroOperator::Inc);

    OutputInteger(nextPosition);
    OutputOperator(TMacroOperator::Goto);
    Variables.erase(var.str);
  } else {
    GetValues(';'); // Initialization
    int nextPosition = fout.Size();
    GetValues(';'); // Condition
    breaks.push_back(OutputPositionPlaceholder());
    OutputOperator(TMacroOperator::IfThen);

    TByteVector orgFOut = std::move(fout);
    fout = {};
    GetValues(')'); // Final Expression
    TByteVector finalExpression = std::move(fout);
    fout = std::move(orgFOut);

    GetSentence(';'); // Loop Body
    continuePosition = fout.Size();
    fout.Write(finalExpression);

    OutputInteger(nextPosition);
    OutputOperator(TMacroOperator::Goto);
  }

  FillPositionPlaceholders(breaks, fout.Size());
  Breaks = originalBreaks;

  FillPositionPlaceholders(continues, continuePosition);
  Continues = originalContinues;
}
//---------------------------------------------------------------------------
void TCompiler::GetLegacyFor()
{
  lex->Get(); // '('
  CMCElement var  = lex->Get(); // 変数
  if (!IsKnownVariable(var)) {
    Variables.insert(var.str);
  }
  lex->Get(); // "To"

  Output(var);
  OutputInteger(1);
  Output("=", TType::Ope);
  int nextPosition = fout.Size();

  Output(var);
  GetValues(')'); // Max Value
  OutputOperator(TMacroOperator::LEq);
  int breakPlaceholder = OutputPositionPlaceholder();
  OutputOperator(TMacroOperator::IfThen);

  GetSentence(';'); // Loop Body

  Output(var);
  OutputOperator(TMacroOperator::Inc);
  OutputInteger(nextPosition);
  OutputOperator(TMacroOperator::Goto);
  FillPositionPlaceholder(breakPlaceholder);
}
//---------------------------------------------------------------------------
constexpr char LAMBDA_EOS = 'L';
//---------------------------------------------------------------------------
String TCompiler::GetFunction(TFunctionType functionType,
    const String& paramName)
{
  std::set<String> orgVariables = std::move(Variables);
  std::set<String> orgConstants = std::move(Constants);

  String functionName;
  if (functionType == TFunctionType::Lambda) {
    functionName = ++DummyIdentifier;
  } else {
    functionName = lex->Get().str;
    if (functionName == "(") {
      functionName = ++DummyIdentifier;
    } else if (lex->Get().str == "(") {
      ImportedFunctions[functionName] = InName + "\n" + functionName;
    } else {
      throw CMCException(L"function文が不正です：" + functionName);
    }
  }

  Variables.clear();
  Constants.clear();
  if (functionType == TFunctionType::Method) {
    Variables.insert("this");
    Constants.insert("this");
  }

  std::vector<String> parameters;
  int minArgs = 0;
  bool varArg = false;
  TByteVector orgFOut = std::move(fout);
  fout = {};
  if (paramName != "") {
    Variables.insert(paramName);
    parameters.push_back(paramName);
    minArgs = 1;
  } else if (lex->GetNext().str == ")") {
    lex->Get();
  } else {
    while (true) {
      CMCElement e = lex->Get();
      if (e.str == "...") {
        varArg = true;
        e = lex->Get();
      }
      if (e.type != TType::Var) {
        throw CMCException(L"引数名が不正です：" + e.str);
      }
      if (e.isSystemVar() || Variables.count(e.str) > 0) {
        throw CMCException(L"引数名がすでに使用されています：" + e.str);
      }
      Variables.insert(e.str);
      parameters.push_back(e.str);
      e = lex->Get();
      if (e.str == '=') {
        OutputInteger(parameters.size());
        int placeholder = OutputPositionPlaceholder();
        OutputOperator(TMacroOperator::DefParam);
        GetSentence(LAMBDA_EOS, /* allowBlock= */ false);
        FillPositionPlaceholder(placeholder);
        e = lex->Get();
      } else if (!varArg) {
        minArgs = parameters.size();
      }
      if (e.str == ')') {
        break;
      } else if (varArg) {
        throw CMCException(L") が必要です：" + e.str);
      } else if (e.str != ',') {
        throw CMCException(L", もしくは ) が必要です：" + e.str);
      }
    }
  }
  if (varArg) {
    OutputInteger(parameters.size() - 1);
    OutputOperator(TMacroOperator::VarArg);
  }
  for (int i = 0; i < parameters.size(); i++) {
    Output(parameters[i], TType::Var);
  }
  bool funcEqual = false;
  String outName = GetMacroModuleName(
      InName, functionName, minArgs, varArg || minArgs < parameters.size());
  if (functionType == TFunctionType::Lambda) {
    CMCElement arrow = lex->Get();
    if (arrow.str != "=>") {
      throw CMCException(L"ラムダ式が不正です：" + arrow.str);
    }
    if (lex->GetNext().str != "{") {
      funcEqual = true;
    }
  } else if (lex->GetNext().str == ";") {
    fout = std::move(orgFOut);
    Variables = std::move(orgVariables);
    Constants = std::move(orgConstants);
    return outName;
  } else if (lex->GetNext().str == "=") {
    lex->Get();
    funcEqual = true;
  }

  wchar_t paramCount = parameters.size() * 2;
  Output(String(paramCount) + "func=", TType::Func);

  if (functionType != TFunctionType::Lambda) {
    // Ok to use these pre-defined variables.
    Variables.insert("x");
    Variables.insert("y");
    Variables.insert("Left");
    Variables.insert("Top");
  }

  if (funcEqual) {
    GetReturn(LAMBDA_EOS);
  } else {
    GetSentence(';');     // 関数本体
  }

  Context->Modules[outName] = std::move(fout);
  fout = std::move(orgFOut);
  Variables = std::move(orgVariables);
  Constants = std::move(orgConstants);
  return outName;
}
//---------------------------------------------------------------------------
void TCompiler::GetReturn(char EOS)
{
  char paramCount;
  GetValues(EOS, &paramCount);
  if (paramCount == 0) {
    OutputInteger(0x7f7f7f7f);
    OutputOperator(TMacroOperator::Goto);
  } else if (paramCount == 1) {
    OutputOperator(TMacroOperator::Return);
  } else {
    throw CMCException(String(L"return 文に引数が") +
        static_cast<int>(paramCount) + L"個あります。");
  }
}
//---------------------------------------------------------------------------
void TCompiler::GetLambda(const String& paramName)
{
  std::set<String> orgCapturableVariables = CapturableVariables;
  CapturableVariables.insert(Variables.begin(), Variables.end());
  std::set<String> orgCapturedVariables = std::move(CapturedVariables);
  CapturedVariables.clear();

  String functionName = GetFunction(TFunctionType::Lambda, paramName);
  if (CapturedVariables.empty()) {
    Output(functionName, TType::String);
  } else {
    Output(String(L'\0') + L"{}", TType::Func);
    Output("", TType::String);
    Output(functionName, TType::String);
    OutputOperator(TMacroOperator::ObjKey);

    for (const String& name : CapturedVariables) {
      Output(name, TType::String);
      if (Variables.count(name) == 0) {
        Output("this", TType::Var);
        Output(name, TType::String);
        Output(".", TType::Ope);
        orgCapturedVariables.insert(name);
      } else {
        Output(name, TType::Var);
      }
      OutputOperator(TMacroOperator::ObjKey);
    }
  }

  CapturableVariables = std::move(orgCapturableVariables);
  CapturedVariables = std::move(orgCapturedVariables);
}
//---------------------------------------------------------------------------
void TCompiler::GetCell()
{
  char paramCount;
  GetValues(']', &paramCount);
  if (paramCount == 2) {
    OutputOperator(TMacroOperator::Cell);
  } else {
    throw CMCException(String(L"[x,y] 形式に , が") +
        static_cast<int>(paramCount) + L"個あります。");
  }
}
//---------------------------------------------------------------------------
void TCompiler::Output(CMCElement e)
{
  if (e.isSystemVar()) {
    fout.WriteType(TByteCodeType::SystemVar);
    fout.WriteString(e.str);
  } else if (e.type != TType::Structure) {
    Output(e.str, e.type);
  } else if (e.jump != 0) {
    FillPositionPlaceholder(e.jump);
  }
}
//---------------------------------------------------------------------------
void TCompiler::Output(const String& str, TType type) {
  switch (type) {
    case TType::String: {
      fout.WriteType(TByteCodeType::String);
      fout.WriteString(str);
      break;
    }
    case TType::Func: {
      fout.WriteType(TByteCodeType::Func);
      fout.WriteString(str);
      break;
    }
    case TType::Var: {
      fout.WriteType(TByteCodeType::Var);
      fout.WriteString(str);
      break;
    }
    case TType::Ope: {
      AnsiString ansiStr = str;
      if (ansiStr.Length() == 1) {
        fout.WriteType(TByteCodeType::Ope);
        fout.WriteOperator(static_cast<TMacroOperator>(ansiStr[1]));
      } else {
        TMacroOperator c = ToOperator(str);
        if (c == TMacroOperator::Unknown) {
          throw CMCException(L"サポートされていない演算子です：" + str);
        } else {
          fout.WriteType(TByteCodeType::Ope);
          fout.WriteOperator(c);
        }
      }
      break;
    }
    case TType::Integer: {
      fout.WriteType(TByteCodeType::Integer);
      fout.WriteInteger(str.ToInt());
      break;
    }
    case TType::Double: {
      fout.WriteType(TByteCodeType::Double);
      fout.WriteDouble(str.ToDouble());
      break;
    }
    case TType::RegExp: {
      int p = str.LastDelimiter("/");
      fout.WriteType(TByteCodeType::String);
      fout.WriteString(str.SubString(2, p - 2));
      fout.WriteType(TByteCodeType::String);
      fout.WriteString(str.SubString(p + 1, str.Length()));
      fout.WriteType(TByteCodeType::Func);
      fout.WriteString("\x02RegExp");
      break;
    }
    case TType::Structure: {
      throw CMCException(L"Cannot output Structure element: " + str);
    }
  }
}
//---------------------------------------------------------------------------
void TCompiler::OutputInteger(int value)
{
  fout.WriteType(TByteCodeType::Integer);
  fout.WriteInteger(value);
}
//---------------------------------------------------------------------------
void TCompiler::OutputOperator(TMacroOperator op)
{
  fout.WriteType(TByteCodeType::Ope);
  fout.WriteOperator(op);
}
//---------------------------------------------------------------------------
int TCompiler::OutputPositionPlaceholder()
{
  fout.WriteType(TByteCodeType::Integer);
  int position = fout.Size();
  fout.WriteInteger(0);
  return position;
}
//---------------------------------------------------------------------------
void TCompiler::FillPositionPlaceholder(int placeholder)
{
  fout.WriteInteger(fout.Size(), placeholder);
}
//---------------------------------------------------------------------------
void TCompiler::FillPositionPlaceholders(
    const std::vector<size_t>& placeholders, int position)
{
  for (size_t placeholder : placeholders) {
    fout.WriteInteger(position, placeholder);
  }
}
//---------------------------------------------------------------------------
void TCompiler::Push(CMCElement e, std::deque<CMCElement> *L)
{
  if (e.iseof()) return;
  while (L->size() > 0) {
    const CMCElement& b = L->back();
    if (b.pri > e.pri || (b.pri == e.pri && b.jump == 0)) {
      Output(b);
      L->pop_back();
    } else {
      break;
    }
  }
  L->push_back(e);
}
//---------------------------------------------------------------------------
void TCompiler::PushAll(std::deque<CMCElement> *L)
{
  while (L->size() > 0) {
    Output(L->back());
    L->pop_back();
  }
}
//---------------------------------------------------------------------------
String TCompiler::GetObject()
{
  String constructor = "";
  Output(String(L'\0') + L"{}", TType::Func);
  while (true) {
    CMCElement key = lex->Get();
    if (key.type == TType::Var || key.type == TType::String ||
        key.type == TType::Integer || key.type == TType::Double) {
      CMCElement colon = lex->Get();
      if (colon.str != ":") {
        throw CMCException(
            L"オブジェクトリテラルの形式が正しくありません：" + key.str);
      }
      Output(key);
      bool inBlock = GetValues(',');
      OutputOperator(TMacroOperator::ObjKey);
      if (!inBlock) {
        return constructor;
      }
    } else if (key.type == TType::Func) {
      Output(key.str, TType::Var);
      String functionName = GetFunction(TFunctionType::Method);
      Output(functionName, TType::String);
      OutputOperator(TMacroOperator::ObjKey);
      if (lex->GetNext().str == ",") { lex->Get(); }
      if (key.str == "constructor") { constructor = functionName; }
    } else if (key.str == "}") {
      return constructor;
    } else if (key.iseof()) {
      throw CMCException(L"オブジェクトリテラルが終了していません。");
    } else {
      throw CMCException(
          L"オブジェクトリテラルの形式が正しくありません：" + key.str);
    }
  }
}
//---------------------------------------------------------------------------
void TCompiler::GetObjectKey()
{
  char paramCount;
  GetValues(']', &paramCount);
  if (paramCount != 1) {
    throw CMCException(L"obj[key] 形式が正しくありません。");
  }
  Output(".", TType::Ope);
}
//---------------------------------------------------------------------------
void TCompiler::GetClass()
{
  String name = lex->Get().str;
  String paren = lex->Get().str;
  if (paren != "{") {
    throw CMCException(L"クラス宣言には { が必要です：" + paren);
  }
  ImportedFunctions[name] = InName + "\n" + name;
  TByteVector orgFOut = std::move(fout);
  fout = {};
  String constructor = GetObject();

  String outName;
  int p = constructor.LastDelimiter("/");
  if (p > 0) {
    outName = InName + "\n" + name
        + constructor.SubString(p, constructor.Length());
    Output(String(L'\0') + L"(constructor)", TType::Func);
  } else {
    outName = GetMacroModuleName(InName, name, 0, false);
  }

  OutputOperator(TMacroOperator::Return);
  Context->Modules[outName] = std::move(fout);
  fout = std::move(orgFOut);
}
//---------------------------------------------------------------------------
void TCompiler::GetImport()
{
  CMCElement e = lex->Get();
  if (e.str != "{") {
    throw CMCException(L"import 文に { が必要です：" + e.str);
  }
  std::map<String, String> nameMap;
  while (true) {
    e = lex->Get();
    if (e.type != TType::Var) {
      throw CMCException(L"import する関数名・クラス名が不正です：" + e.str);
    }
    String originalName = e.str;
    String aliasName = originalName;
    e = lex->Get();
    if (e.str == "as") {
      e = lex->Get();
      if (e.type != TType::Var) {
        throw CMCException(L"import の別名が不正です：" + e.str);
      }
      aliasName = e.str;
      e = lex->Get();
    }
    nameMap[aliasName] = originalName;
    if (e.str == "}") { break; }
    if (e.str != ",") {
      throw CMCException(L", もしくは } が必要です：" + e.str);
    }
  }
  e = lex->Get();
  if (e.str != "from") {
    throw CMCException(L"import 文に from が必要です：" + e.str);
  }
  e = lex->Get();
  if (e.type != TType::String) {
    throw CMCException(L"import するファイル名が不正です：" + e.str);
  }
  String libName = e.str;
  if (std::find(import.begin(), import.end(), libName) == import.end()) {
    import.push_back(libName);
  }
  for (const auto& [aliasName, originalName] : nameMap) {
    ImportedFunctions[aliasName] = libName + "\n" + originalName;
  }
  e = lex->Get();
  if (e.str != ";") {
    throw CMCException(L"import 文に ; が必要です：" + e.str);
  }
}
//---------------------------------------------------------------------------
bool TCompiler::GetValues(char EOS, char *paramCount)
{
  return GetSentence(EOS, false, paramCount);
}
//---------------------------------------------------------------------------
bool IsLambda(TTokenizer *lex)
{
  CMCElement next0 = lex->GetNext(0);
  CMCElement next1 = lex->GetNext(1);
  if (next0.type == TType::Structure && next0.str == ")" &&
      next1.type == TType::Ope && next1.str == "=>") {
    return true;
  }
  if (next0.type == TType::Var) {
    if ((next1.type == TType::Structure && next1.str == ",") ||
        (next1.type == TType::Ope && next1.str == "=")) {
      return true;
    }
    CMCElement next2 = lex->GetNext(2);
    if (next1.type == TType::Structure && next1.str == ")" &&
        next2.type == TType::Ope && next2.str == "=>") {
      return true;
    }
  }
  if (next0.type == TType::Ope && next0.str == "...") {
    return true;
  }
  return false;
}
//---------------------------------------------------------------------------
bool TCompiler::GetSentence(char EOS, bool allowBlock, char *paramCount)
{
  char params = 1;
  bool firstloop = true;
  std::deque<CMCElement> ls;
  while (true) {
    if (EOS == LAMBDA_EOS) {
      CMCElement next = lex->GetNext();
      if (next.type == TType::Structure &&
          (next.str == ',' || next.str == ';' || next.str == ')' ||
           next.str == ']' || next.str == '}')) {
        PushAll(&ls);
        if (paramCount) {
          *paramCount = firstloop ? 0 : params;
        }
        return true;
      }
    }

    CMCElement e = lex->Get();
    if (e.iseof()) {
      PushAll(&ls);
      return false;
    } else if (e.type == TType::Structure) {
      char c = e.str[1];

      switch (c) {
      case ';': case ')': case ']':
        if (c != EOS) {
          if (EOS == ':') {
            throw CMCException(L": が見つかりません。");
          } else {
            throw CMCException(L"括弧の対応が正しくありません。");
          }
        }
        PushAll(&ls);
        if (paramCount) {
          *paramCount = firstloop ? 0 : params;
        }
        return true;
      case '}':
        if (EOS == '}') {
          PushAll(&ls);
          return true;
        }
        if (EOS == ',') { // Used for object literals.
          PushAll(&ls);
          return false;
        }
        if (!firstloop) {
          throw CMCException(L"} の前に ; が必要です。");
        }
        return false; // ブロック終了
      case '(':
        if (IsLambda(lex.get())) {
          GetLambda();
        } else {
          GetValues(')');
        }
        break;
      case '{':
        if (firstloop && allowBlock) {
          GetBlock();
          return true; // 外側のブロックは終了しない
        }
        GetObject();
        break;
      case ',':
        if (c == EOS) {
          PushAll(&ls);
          if (paramCount) {
            *paramCount = firstloop ? 0 : params;
          }
          return true;
        } else if (EOS == ':') {
          throw CMCException(L": が見つかりません。");
        }
        params++;
        Push(e, &ls);
        break;
      case '[':
        if (ls.size() > 0) {
          const CMCElement& prev = ls.back();
          if (prev.type == TType::Var || prev.type == TType::Func ||
              prev.type == TType::String || prev.str == '[') {
            Push(e, &ls);
            GetObjectKey();
            break;
          }
        }
        GetCell();
        break;
      }
    } else if (e.type == TType::Func) {
      if (e.str == "function") {
        String funcName = GetFunction(TFunctionType::Function);
        if (firstloop && allowBlock) {
          return true;
        }
        Push(CMCElement(funcName, prElement, TType::String), &ls);
      } else if (AnsiPos("/" + e.str + "/", "/if/while/for/return/") > 0) {
        if (!firstloop) {
          throw CMCException(e.str + L" の前に ; が必要です。");
        }
        if (e.str == "if") {
          GetIf();
        } else if (e.str == "while") {
          GetWhile();
        } else if (e.str == "for") {
          GetFor();
        } else if (e.str == "return") {
          GetReturn(';');
        }
        return true;
      } else if (firstloop && e.str == "For" &&
          lex->GetNext(1).type == TType::Var &&
          lex->GetNext(2).type == TType::Var &&
          lex->GetNext(2).str.LowerCase() == "to") {
        GetLegacyFor();
        return true;
      } else {
        lex->Get(); // "(" があるはず
        bool isLambdaCall = ((Variables.count(e.str) > 0
                              || CapturableVariables.count(e.str) > 0)
                             && (ls.size() == 0 || ls.back().str != "."));
        if (isLambdaCall) {
          if (Variables.count(e.str) == 0) {
            Output("this", TType::Var);
            Output(e.str, TType::String);
            Output(".", TType::Ope);
            CapturedVariables.insert(e.str);
          } else {
            Output(e.str, TType::Var);
          }
        }
        char paramCount;
        GetValues(')', &paramCount);
        if (e.str == "mid" && lex->GetNext().str == "=" && paramCount == 3 &&
            firstloop) {
          lex->Get(); // "="
          GetValues(';');
          e.str = "\x04" "mid=";
          Push(e, &ls);
          PushAll(&ls);
          return true;
        }
        if (ls.size() > 0 && ls.back().str == ".") {
          e.str = String(++paramCount)  + "." + e.str;
          ls.pop_back();
        } else {
          String prefix =
              isLambdaCall ? String(++paramCount) + ">" : String(paramCount);
          String funcName = ImportedFunctions.count(e.str) > 0
                          ? "$" + ImportedFunctions[e.str] : e.str;
          e = CMCElement(prefix + funcName, prElement, TType::Func);
        }
        Push(e, &ls);
      }
    } else if (e.type == TType::Var) {
      bool isUndefined = !IsKnownVariable(e);
      if (ls.size() > 0 && ls.back().str == ".") {
        Push(CMCElement(e.str, prElement, TType::String), &ls);
      } else if (lex->GetNext().str == "." && isUndefined) {
        lex->Get(); // "."
        CMCElement f = lex->Get();
        if (lex->GetNext().str != "(") {
          throw CMCException(L"値が代入されていない変数です：" + e.str);
        }
        lex->Get(); // "("
        char paramCount;
        GetValues(')', &paramCount);
        String libName = MaybeAddLibToLibName(e.str + ".cms");
        if (std::find(import.begin(), import.end(), libName) == import.end()) {
          import.push_back(libName);
        }
        String internalName =
            String(paramCount) + L"$" + libName + L"\n" + f.str;
        Push(CMCElement(internalName, prElement, TType::Func), &ls);
      } else if (IsVarDeclaration(e, lex->GetNext())) {
        bool isConst = (e.str == "const");
        e = lex->Get();
        if (IsKnownVariable(e)) {
          throw CMCException(L"変数名がすでに使用されています：" + e.str);
        } else if (isConst && lex->GetNext().str != "=") {
          throw CMCException(
              L"定数宣言が不正です。「=」で初期値を代入してください：" + e.str);
        }
        Variables.insert(e.str);
        if (isConst) {
          Constants.insert(e.str);
        }
        Push(e, &ls);
      } else if (e.str == "break" && firstloop && lex->GetNext().str == ";") {
        if (!Breaks) {
          throw CMCException(L"break はループ内でのみ使用できます。");
        }
        Breaks->push_back(OutputPositionPlaceholder());
        OutputOperator(TMacroOperator::Goto);
      } else if (e.str == "continue" && firstloop
                 && lex->GetNext().str == ";") {
        if (!Continues) {
          throw CMCException(L"continue はループ内でのみ使用できます。");
        }
        Continues->push_back(OutputPositionPlaceholder());
        OutputOperator(TMacroOperator::Goto);
      } else if (e.str == "class" && lex->GetNext().type == TType::Var) {
        if (!firstloop) {
          throw CMCException(e.str + L" 宣言の前に ; が必要です。");
        }
        GetClass();
        return true;
      } else if (e.str == "import" && lex->GetNext().str == "{") {
        if (!firstloop) {
          throw CMCException(e.str + L" 文の前に ; が必要です。");
        }
        GetImport();
        return true;
      } else if (e.str == "new" &&
          (lex->GetNext().type == TType::Func ||
           lex->GetNext().type == TType::Var)) {
        // Ignore.
      } else if (lex->GetNext().str == "=>") {
        GetLambda(e.str);
      } else if (lex->GetNext().type != TType::Structure &&
          lex->GetNext().type != TType::Ope) {
        throw CMCException(e.str + L" と " + lex->GetNext().str
            + L" の間に演算子が必要です。");
      } else {
        if (isUndefined) {
          if (lex->GetNext().str != "=") {
            throw CMCException(L"値が代入されていない変数です：" + e.str);
          }
          Variables.insert(e.str);
        } else if (lex->GetNext().str == "=") {
          if (Constants.count(e.str) > 0) {
            throw CMCException(L"定数への再代入はできません：" + e.str);
          } else if (CapturableVariables.count(e.str) > 0) {
            throw CMCException(L"ラムダ式内では変数への再代入はできません：" +
                               e.str);
          }
        } else if (Variables.count(e.str) == 0 &&
                   CapturableVariables.count(e.str) > 0) {
          Push(CMCElement("this", prElement, TType::Var), &ls);
          Push(CMCElement("."), &ls);
          CapturedVariables.insert(e.str);
          e.type = TType::String;
        }
        Push(e, &ls);
      }
    } else if (e.type == TType::Ope) {
      if (e.str == "::") {
        CMCElement f = lex->Get();
        if (lex->GetNext().str != "(") {
          throw CMCException(L"関数呼び出しには () が必要です：" + f.str);
        }
        lex->Get(); // "("
        char paramCount;
        GetValues(')', &paramCount);
        Push(CMCElement(String(paramCount) + f.str, prElement, TType::Func),
            &ls);
      } else if (e.str == "&&" || e.str == "||" || e.str == "&" ||
                 e.str == "|") {
        Push(CMCElement("", e.pri, TType::Structure), &ls);
        int jump = OutputPositionPlaceholder();
        Output(e);
        Push(CMCElement("", e.pri, TType::Structure, jump), &ls);
      } else if (e.str == "?") {
        Push(CMCElement("", e.pri, TType::Structure), &ls);
        int jumpFalse = OutputPositionPlaceholder();
        Output(e);
        GetValues(':');
        int jumpTrue = OutputPositionPlaceholder();
        OutputOperator(TMacroOperator::Jump);
        FillPositionPlaceholder(jumpFalse);
        Push(CMCElement("", e.pri, TType::Structure, jumpTrue), &ls);
      } else if (e.str == ":") {
        PushAll(&ls);
        if (EOS != ':') {
          throw CMCException(L": の位置が正しくありません。");
        }
        return true;
      } else {
        Push(e, &ls);
      }
    } else {
      if (lex->GetNext().type != TType::Structure &&
          lex->GetNext().type != TType::Ope) {
        throw CMCException(e.str + L" と " + lex->GetNext().str
            + L" の間に演算子が必要です。");
      }
      Push(e, &ls);
    }
    firstloop = false;
  }
}
//---------------------------------------------------------------------------
void TCompiler::GetBlock()
{
  while(GetSentence(';'));
}
//---------------------------------------------------------------------------
String TCompiler::MaybeAddLibToLibName(const String& libName)
{
  for (const String& dir : Context->Dirs) {
    if (FileExists(dir + libName)) {
      return libName;
    }
  }
  for (const String& dir : Context->Dirs) {
    if (FileExists(dir + "lib/" + libName)) {
      return "lib/" + libName;
    }
  }
  throw CMCException(libName + L"\nファイルが見つかりません。");
}
//---------------------------------------------------------------------------
bool TCompiler::Compile(const String& string, const String& filePath,
    const String& libName, bool showMessage)
{
  InName = libName;
  Fail = false;
  lex = std::make_unique<TTokenizer>(string);
  fout = {};
  // Ok to use these pre-defined variables.
  Variables.insert("x");
  Variables.insert("y");
  Variables.insert("Left");
  Variables.insert("Top");

  try {
    GetBlock();
  } catch (CMCException e) {
    if (showMessage) {
      Application->MessageBox(
          (filePath + "\n" + lex->y + L"行目\t" + lex->x + L"文字目\n"
              + e.Message).c_str(),
          L"Cassava Macro Compiler", 0);
    }
    Fail = true;
  } catch (Exception *e) {
    if (showMessage) {
      Application->MessageBox(
          (filePath + "\n" + lex->y + L"行目\t" + lex->x + L"文字目\n"
              + e->Message).c_str(),
          L"Cassava Macro Compiler", 0);
    }
    Fail = true;
  }

  if (!Fail) {
    Context->Modules[libName] = std::move(fout);
  }

  return !Fail;
}
//---------------------------------------------------------------------------
bool CompileMacro(const String* source, const String& name,
    TMacroContext *context, bool showMessage)
{
  TCompiler compiler(context);
  compiler.import.push_back(name);
  int processed = 0;

  if (source != nullptr) {
    try {
      bool ok = compiler.Compile(*source, name, name, showMessage);
      if (!ok) { return false; }
      processed = 1;
    } catch (Exception *e) {
      if (showMessage) {
        Application->MessageBox((name + "\n" + e->Message).c_str(),
                                L"Cassava Macro Compiler", 0);
      }
      return false;
    }
  }

  for (int i = processed; i < compiler.import.size(); i++) {
    String libName = compiler.import[i];
    String libFileName = "";
    try {
      if (libName.Pos(":") > 0 || libName.SubString(1, 1) == "\\") {
        libFileName = libName;
      } else {
        for (const String& dir : context->Dirs) {
          String pathName = dir + libName;
          if (FileExists(pathName)) {
            libFileName = pathName;
            break;
          }
        }
      }
      if (libFileName == "" || !FileExists(libFileName)) {
        if (showMessage) {
          Application->MessageBox(
              (libName + L"\nファイルが見つかりません。").c_str(),
              L"Cassava Macro Compiler", 0);
        }
        return false;
      }
      std::unique_ptr<TFileStream> file = std::make_unique<TFileStream>(
          libFileName, fmOpenRead | fmShareDenyNone);
      int filelength = file->Size;
      TBytes bytes;
      bytes.Length = filelength;
      filelength = file->Read(bytes, filelength);
      String string;
      try {
        string = TEncoding::UTF8->GetString(bytes);
      } catch (...) {
        string = TEncoding::GetEncoding(932)->GetString(bytes);
      }
      bool ok = compiler.Compile(string, libFileName, libName, showMessage);
      if (!ok) { return false; }
    } catch (Exception *e) {
      if (showMessage) {
        Application->MessageBox((libFileName + "\n" + e->Message).c_str(),
                                L"Cassava Macro Compiler", 0);
      }
      return false;
    }
  }
  return true;
}
//---------------------------------------------------------------------------
bool CompileMacro(const String& fileName, TMacroContext *context,
    bool showMessage)
{
  return CompileMacro(nullptr, fileName, context, showMessage);
}
//---------------------------------------------------------------------------
String GetMacroModuleName(const String& fileName, const String& funcName,
    const String& argCount, bool varArg)
{
  return fileName + "\n" + funcName + (varArg ? "/+" : "/") + argCount;
}
//---------------------------------------------------------------------------
