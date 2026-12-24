//---------------------------------------------------------------------------
#ifndef EncodedWriterH
#define EncodedWriterH
//---------------------------------------------------------------------------
#include <vcl.h>
//---------------------------------------------------------------------------
class EncodedWriter {
private:
  TStream *Stream;
  TEncoding *Encoding;
  bool UseBom;
public:
  EncodedWriter(TStream *s, TEncoding *encoding, bool useBom);
  void Write(const String& data);
  void SetEncoding(TEncoding *encoding);
};
//---------------------------------------------------------------------------
#endif
