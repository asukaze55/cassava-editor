//---------------------------------------------------------------------------
#pragma hdrstop
#include "EncodedWriter.h"
//---------------------------------------------------------------------------
EncodedWriter::EncodedWriter(TStream *s, TEncoding *encoding, bool useBom)
  : Stream(s), Encoding(encoding), UseBom(useBom) {}
//---------------------------------------------------------------------------
void EncodedWriter::Write(const String& data)
{
  if (data.Length() > 0) {
    if (UseBom) {
      if (Encoding == TEncoding::UTF8) {
        Stream->Write("\xef\xbb\xbf", 3);
      } else if (Encoding == TEncoding::Unicode) {
        Stream->Write("\xff\xfe", 2);
      } else if (Encoding == TEncoding::BigEndianUnicode) {
        Stream->Write("\xfe\xff", 2);
      }
      UseBom = false;
    }
    TBytes bytes = Encoding->GetBytes(data);
    Stream->Write(bytes, bytes.Length);
  }
}
//---------------------------------------------------------------------------
void EncodedWriter::SetEncoding(TEncoding *encoding)
{
  Encoding = encoding;
}
//---------------------------------------------------------------------------
#pragma package(smart_init)
