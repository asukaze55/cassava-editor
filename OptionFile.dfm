object frOptionFile: TfrOptionFile
  Left = 0
  Top = 0
  Width = 360
  Height = 400
  TabOrder = 0
  TabStop = True
  object gbLock: TGroupBox
    Left = 3
    Top = 85
    Width = 354
    Height = 83
    Caption = #25490#20182#21046#24481
    TabOrder = 1
    object Label1: TLabel
      Left = 12
      Top = 25
      Width = 87
      Height = 15
      Caption = #12501#12449#12452#12523#12398#12525#12483#12463#65306
    end
    object cbCheckTimeStamp: TCheckBox
      Left = 12
      Top = 51
      Width = 338
      Height = 17
      Caption = #12501#12449#12452#12523#12398#12479#12452#12512#12473#12479#12531#12503#12434#12481#12455#12483#12463#12377#12427
      TabOrder = 1
    end
    object cbLockFile: TComboBox
      Left = 136
      Top = 24
      Width = 214
      Height = 23
      Style = csDropDownList
      ItemIndex = 0
      TabOrder = 0
      Text = #12525#12483#12463#12375#12394#12356
      Items.Strings = (
        #12525#12483#12463#12375#12394#12356
        #22793#26356#12375#12383#12501#12449#12452#12523#12434#12525#12483#12463
        #38283#12356#12390#12356#12427#12501#12449#12452#12523#12434#12525#12483#12463)
    end
  end
  object gbCharCode: TGroupBox
    Left = 3
    Top = 174
    Width = 354
    Height = 83
    Caption = #25991#23383#12467#12540#12489
    TabOrder = 2
    object lblDefaultEncoding: TLabel
      Left = 12
      Top = 51
      Width = 94
      Height = 15
      Caption = #27161#28310#25991#23383#12467#12540#12489#65306
    end
    object cbCheckKanji: TCheckBox
      Left = 12
      Top = 25
      Width = 338
      Height = 17
      Caption = #12525#12540#12489#26178#12395#25991#23383#12467#12540#12489#12434#21028#21029#12377#12427
      TabOrder = 0
    end
    object cbDefaultEncoding: TComboBox
      Left = 112
      Top = 48
      Width = 121
      Height = 23
      Style = csDropDownList
      TabOrder = 1
      Items.Strings = (
        'UTF-8'
        'UTF-8 (BOM '#20184#12365')'
        'Shift-JIS')
    end
    object cbDefaultLineSeparators: TComboBox
      Left = 239
      Top = 48
      Width = 110
      Height = 23
      Style = csDropDownList
      TabOrder = 2
      Items.Strings = (
        'CR+LF'
        'LF'
        'CR'
        #12475#12523#20869#25913#34892#12398#12415'LF')
    end
  end
  object gbOpen: TGroupBox
    Left = 3
    Top = 3
    Width = 354
    Height = 77
    Caption = #38283#12367
    TabOrder = 0
    object cbNewWindow: TCheckBox
      Left = 12
      Top = 24
      Width = 337
      Height = 17
      Caption = #12501#12449#12452#12523#12434#26032#12375#12356#12454#12451#12531#12489#12454#12391#38283#12367
      TabOrder = 0
    end
    object cbTitleFullPath: TCheckBox
      Left = 12
      Top = 47
      Width = 337
      Height = 17
      Caption = #12501#12449#12452#12523#21517#12434#12501#12523#12497#12473#12391#34920#31034
      TabOrder = 1
    end
  end
end
