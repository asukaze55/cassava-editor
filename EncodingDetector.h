//---------------------------------------------------------------------------
#ifndef EncodingDetectorH
#define EncodingDetectorH
//---------------------------------------------------------------------------
#include <vcl.h>
//---------------------------------------------------------------------------
constexpr int CHARCODE_SJIS = 0;
constexpr int CHARCODE_EUC = 1;
constexpr int CHARCODE_JIS = 2;
constexpr int CHARCODE_UTF8 = 3;
constexpr int CHARCODE_UTF16LE = 4;
constexpr int CHARCODE_UTF16BE = 5;
//---------------------------------------------------------------------------
constexpr int CODE_PAGE_SJIS = 932;
constexpr int CODE_PAGE_EUC = 20932;
constexpr int CODE_PAGE_JIS = 50221;
constexpr int CODE_PAGE_UTF8 = 65001;
constexpr int CODE_PAGE_UTF16LE = 1200;
constexpr int CODE_PAGE_UTF16BE = 1201;
//---------------------------------------------------------------------------
enum class TLineSeparator : int {
  CrLf = 0,
  Lf = 10,
  Cr = 13
};
//---------------------------------------------------------------------------
inline String LineSeparatorString(TLineSeparator LineSeparator) {
  switch (LineSeparator) {
    case TLineSeparator::CrLf:
      return L"\r\n";
    case TLineSeparator::Lf:
      return L"\n";
    case TLineSeparator::Cr:
      return L"\r";
  }
}
//---------------------------------------------------------------------------
struct TLineSeparators {
  TLineSeparator Code = TLineSeparator::CrLf;
  TLineSeparator InCellCode = TLineSeparator::CrLf;
};
//---------------------------------------------------------------------------
class TEncodingDetector {
public:
  bool Enabled;
  TEncoding *DefaultEncoding;
  bool DefaultUseBom;
  TLineSeparators DefaultLineSeparators;
 
  TEncodingDetector() : Enabled(true), DefaultEncoding(TEncoding::UTF8),
      DefaultUseBom(false),
      DefaultLineSeparators({TLineSeparator::CrLf, TLineSeparator::CrLf}) {}
  TEncoding *Detect(const String& fileName) const;
  TLineSeparators DetectLineSeparators(const TCharArray &charArray,
      bool useQuote) const;
};
//---------------------------------------------------------------------------
TEncoding *ToEncoding(int charCode);
int ToCharCode(TEncoding *encoding);
//---------------------------------------------------------------------------
#endif
