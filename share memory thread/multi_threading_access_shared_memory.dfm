object Form1: TForm1
  Left = 0
  Top = 0
  Caption = 'Form1'
  ClientHeight = 332
  ClientWidth = 654
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'Tahoma'
  Font.Style = []
  OldCreateOrder = False
  OnCreate = FormCreate
  PixelsPerInch = 96
  TextHeight = 13
  object Memo1: TMemo
    Left = -3
    Top = 0
    Width = 649
    Height = 81
    Align = alCustom
    Lines.Strings = (
      'Memo1')
    ScrollBars = ssVertical
    TabOrder = 0
  end
  object btn1: TButton
    Left = 583
    Top = 299
    Width = 63
    Height = 25
    Caption = 'btn1'
    TabOrder = 1
    OnClick = btn1Click
  end
  object Memo2: TMemo
    Left = -1
    Top = 79
    Width = 647
    Height = 90
    Lines.Strings = (
      'Memo2')
    ScrollBars = ssVertical
    TabOrder = 2
  end
  object Memo3: TMemo
    Left = 0
    Top = 168
    Width = 646
    Height = 89
    Lines.Strings = (
      'Memo3')
    ScrollBars = ssVertical
    TabOrder = 3
  end
end
