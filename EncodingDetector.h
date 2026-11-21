//---------------------------------------------------------------------------
#ifndef EncodingDetectorH
#define EncodingDetectorH
//---------------------------------------------------------------------------
#include <vcl.h>
//---------------------------------------------------------------------------
enum TCharCode {
  CHARCODE_AUTO = -1,
  CHARCODE_SJIS = 0,
  CHARCODE_EUC = 1,
  CHARCODE_JIS = 2,
  CHARCODE_UTF8 = 3,
  CHARCODE_UTF16LE = 4,
  CHARCODE_UTF16BE = 5
};
//---------------------------------------------------------------------------
enum TCodePage {
  CODE_PAGE_SJIS = 932,
  CODE_PAGE_EUC = 20932,
  CODE_PAGE_JIS = 50221,
  CODE_PAGE_UTF8 = 65001,
  CODE_PAGE_UTF16LE = 1200,
  CODE_PAGE_UTF16BE = 1201
};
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
TCharCode ToCharCode(TEncoding * encoding);
//---------------------------------------------------------------------------
#endif
