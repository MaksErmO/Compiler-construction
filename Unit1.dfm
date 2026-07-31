object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 641
  ClientWidth = 1474
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  OnCreate = FormCreate
  TextHeight = 15
  object Button1: TButton
    Left = 248
    Top = 536
    Width = 75
    Height = 25
    Caption = #1056#1072#1079#1086#1073#1088#1072#1090#1100
    TabOrder = 0
    OnClick = Button1Click
  end
  object Memo1: TMemo
    Left = 24
    Top = 8
    Width = 241
    Height = 354
    TabOrder = 1
  end
  object Button2: TButton
    Left = 440
    Top = 536
    Width = 75
    Height = 25
    Caption = #1044#1072#1085#1085#1099#1077
    TabOrder = 2
    OnClick = Button2Click
  end
  object StringGrid1: TStringGrid
    Left = 304
    Top = 8
    Width = 129
    Height = 354
    TabOrder = 3
  end
  object StringGrid2: TStringGrid
    Left = 456
    Top = 8
    Width = 681
    Height = 354
    DefaultColWidth = 128
    TabOrder = 4
    RowHeights = (
      24
      23
      24
      24
      24)
  end
  object StringGrid3: TStringGrid
    Left = 1160
    Top = 8
    Width = 320
    Height = 354
    TabOrder = 5
  end
end
