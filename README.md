# 1D-FDTD Simulator (`1d-fdtd-sim`)

C++20 による **1次元 FDTD（Finite-Difference Time-Domain：時間領域差分）法** の電磁界伝播シミュレータと、Python（Matplotlib）を用いた可視化スクリプト群です。

JSON 設定ファイル（`configs/setup.json`）で計算領域・媒質（比誘電率）・構造・波源を定義でき、誘電体界面における電磁波の伝播・反射・透過を数値計算し、アニメーション（HTML / MP4）として可視化できます。

---

## 主な特徴

- **1次元 FDTD ソルバ（C++20 / Yee 格子）**
  - $z$ 方向へ伝播する 1次元 TEM 波（電界 $E_x$・磁界 $H_y$）の Maxwell 方程式をリープフロッグ法で時間発展計算します（理論式の導出メモは [`docs/devmemo.md`](docs/devmemo.md) を参照）。
  - 時間刻み幅 $\Delta t$ はクーラン（CFL）安定条件を満たす $\Delta t = 0.99 \cdot \Delta x / c_0$ で自動算出します。
  - 計算領域の両端に 1次元吸収境界条件（ABC）を実装し、境界からの不要な反射を抑制しています。
- **設定ファイル駆動（JSON ベース）**
  - [`nlohmann/json`](https://github.com/nlohmann/json) を用いた `ConfigParser` により、再コンパイルなしで計算領域長・格子間隔 $\Delta x$・媒質ライブラリ・多層構造・複数波源を変更できます。
  - 表示領域の外側にバッファ領域（`buffer_um`）を自動確保し、領域外からの波源入射や境界効果の分離に対応しています。
- **拡張しやすいオブジェクト指向設計**
  - 波源は抽象基底クラス `Source` として設計しており、以下の 2 種類を切り替え・併用できます。
    - `SineSource`：初期過渡ノイズを抑えるガウス・ランプ立ち上がり付き連続正弦波
    - `PulseSource`：ガウスパルス波源
- **Python による波形アニメーション可視化**
  - `scripts/visualization/plot_fdtd_1d.py` が計算結果（`output/output.csv`）と設定 JSON を読み込み、誘電体領域のシェーディング付きで $E_x$・$H_y$ の時間変化を描画・MP4 出力します。

---

## 処理フロー

```mermaid
flowchart LR
    JSON["configs/setup.json<br/>領域・媒質・構造・波源定義"] --> CPP["fdtd_1d (C++20)<br/>ConfigParser + FDTDSolver1D"]
    CPP --> CSV["output/output.csv<br/>Ex / Hy 時系列データ"]
    JSON --> PY["scripts/visualization/plot_fdtd_1d.py<br/>Matplotlib FuncAnimation"]
    CSV --> PY
    PY --> OUT["Interactive HTML / output/wave.mp4"]
```

---

## ディレクトリ構成

```text
1d-fdtd-sim/
├── CMakeLists.txt                  # CMake ビルド設定 (C++20)
├── configs/
│   └── setup.json                  # シミュレーション条件・構造・波源の定義例
├── docs/
│   └── devmemo.md                  # Maxwell 方程式・1次元 TEM 波の理論メモ
├── include/
│   ├── core/solver.hpp             # 1次元 FDTD ソルバ (FDTDSolver1D)
│   ├── models/material.hpp         # 媒質パラメータ定義 (Material)
│   ├── models/source.hpp           # 波源基底・実装 (Source / PulseSource / SineSource)
│   └── utils/
│       ├── config_parser.hpp       # JSON 設定パーサ (nlohmann/json)
│       └── constant.hpp            # 物理定数 (c0, mu0, eps0 等)
├── src/
│   ├── main.cpp                    # エントリポイント・時間発展ループ
│   ├── core/solver.cpp             # FDTD 更新・吸収境界・CSV 出力
│   └── models/
│       ├── material.cpp
│       └── source.cpp
├── scripts/visualization/
│   └── plot_fdtd_1d.py             # 電界 Ex / 磁界 Hy のアニメーション描画・MP4 出力
└── requirements.txt                # 可視化用 Python 依存パッケージ
```

---

## 動作環境・依存関係

### C++ ソルバ
- C++20 対応コンパイラ（GCC / Clang / MSVC）
- CMake 3.10 以上
- [`nlohmann/json`](https://github.com/nlohmann/json)（ヘッダオンリーライブラリ、例：Ubuntu では `sudo apt install nlohmann-json3-dev`）

### Python 可視化
- Python 3.x（`numpy`, `pandas`, `matplotlib`, `ipython` 等）
- `ffmpeg`（`output/wave.mp4` として動画保存する場合）

---

## ビルド・実行方法

### 1. ソルバのビルドと実行

リポジトリルートで `output/` ディレクトリを作成したうえでビルド・実行します。

```bash
mkdir -p output
cmake -S . -B build
cmake --build build
./build/fdtd_1d
```

実行が完了すると、`output/output.csv` に各保存ステップの $E_x$・$H_y$ 分布が出力されます。

### 2. シミュレーション結果の可視化

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

`scripts/visualization/plot_fdtd_1d.py` は VS Code の Interactive Window（`# %%` セル形式）や Jupyter 環境で実行すると HTML アニメーションがインライン表示され、同時に `output/wave.mp4` へ保存されます。

---

## 設定ファイル（`configs/setup.json`）

| セクション | 主なキー | 説明 |
| :--- | :--- | :--- |
| `settings` | `domain_length`, `dx`, `buffer_um` | 表示領域長・空間刻み幅・両端バッファ幅 [µm] |
| `settings` | `total_steps`, `save_interval` | 総時間ステップ数・CSV 保存間隔 |
| `materials` | `name`, `eps_r`, `sigma` | 媒質名・比誘電率 $\varepsilon_r$・導電率 $\sigma$ |
| `structures` | `material`, `start_um`, `end_um` | 配置する媒質名と空間範囲 [µm] |
| `sources` | `type: "sine"`, `position_um`, `freq`, `ramp_steps`, `ramp_sigma` | ランプ立ち上がり付き連続正弦波（周波数 [Hz]） |
| `sources` | `type: "pulse"`, `position_um`, `t0`, `sigma` | ガウスパルス波源（`t0`, `sigma` はステップ単位） |

デフォルトの `configs/setup.json` では、長さ `100 µm`（$\Delta x = 0.01\,\mu\text{m}$）の領域中央 `40–60 µm` に $\text{SiO}_2$ スラブ（$\varepsilon_r = 3.9$）を配置し、`30 THz` の連続波を入射する設定になっています。

---

## 今後の拡張予定

- 導電率 $\sigma$ を考慮した損失媒質への対応
- PML（Perfectly Matched Layer）吸収境界条件の導入
- 2次元（TM / TE モード）FDTD ソルバへの拡張

---

## ライセンス

[MIT License](LICENSE)
