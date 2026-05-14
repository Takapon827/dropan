# Dropan (2025)

**Takayoshi Nakano**

## Concept

本作は、ペットボトルから滴り落ちる水滴と音の生成を結びつけたインスタレーションである。

単純な仕組みでありながら、滴下は完全に制御できず、不規則なリズムを生み出す。センサーによってその落下を検知し、ランダムに音をスピーカー(2ch)へ出力する仕組みを採用した。

偶然に生じる水滴の落下が、そのまま音楽的構造へと変換される点が特徴である。日常的でありふれたペットボトルから生まれる水滴は、音響として空間に再配置され、鑑賞者に水という素材の不安定さや儚さを体感させる。

---

## System Overview

**正面図（W90cm × H240cm）**

![正面図](1.png)

```
ペットボトル（水滴）
        │
        │ 落下を検知
        ▼
MH-RD Raindrops Sensor × 12
        │
        │ アナログ信号
        ▼
  Arduino Uno × 2
        │
        │ シリアル通信
        ▼
       Max8
        │
        │ 2ch (L/R)
        ▼
SONY SRS-XB01 × 2 (STEREO)
```

- **MH-RD Raindrops Sensor × 12** — 水滴の落下を検知。各センサーにLEDが対応し、反応時に点灯
- **Arduino Uno × 2** — センサー信号をMax8へ送信
- **Max8** — サウンドプログラミング。センサー入力をリアルタイムに音響変換
- **SONY SRS-XB01 × 2** — L/Rステレオスピーカー出力

---

## Hardware

![センサー配置](2.png)

MH-RD Raindrops moduleをグリッド状フレームに12個配置。フレームサイズは幅90cm × 高さ240cm。

---

## Files

| File | Description |
|------|-------------|
| `dropan/` | Arduinoスケッチ等 |
| `rainpan/` | センサー関連スケッチ |
| `rainpan.maxpat` | Max8メインパッチ |
| `test.maxpat` | テスト用Max8パッチ |
| `rainpan.fzz` | Fritzing回路図 |
| `dropan.logicx` | Logic Proプロジェクト |
| `geeeas/` | その他リソース |
| `dropan_systemoverview.pdf` | システム概要ドキュメント |

---

## Requirements

- [Max8](https://cycling74.com/products/max) (Cycling '74)
- Arduino Uno × 2
- MH-RD Raindrops module × 12
- SONY SRS-XB01 × 2

---

## Demo

https://youtu.be/DdsLlyzWUI8

---

## License

© 2025 Takayoshi Nakano. All rights reserved.
