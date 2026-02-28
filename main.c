#include <stdio.h>

// 事前にインストール
// cmake gcc/clang...

// 仕様書C99
// https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1256.pdf

// セットアップ
// $ cmake -S . -B build
// $ cmake --build build

// 実行
// $ ./build/my_app

// ----------------------------------------------------------------------------
/**
 * Chapter 1: The C99 Environment & Execution Model 
 * * [学習のポイント]
 * 1. 戻り値 int main(void) の重要性
 * 2. C99から導入された「変数の自由な宣言位置」
 * 3. コンパイラへの規格指定 (-std=c99)
 */
// ISO/IEC 9899:TC3 Committee Draft — Septermber 7, 2007 WG14/N1256 p24
int main(void)
{
  // 仕様: ホスト環境では戻り値はint。引数がない場合はvoidを明示。

  // 1. C99以前は関数の冒頭でしか変数を宣言できませんでした。
  printf("--- C99 Environment Study ---\n");

  // 2. C99では、必要になったタイミングで変数を宣言できます（Block Scoping）。
  int status = 1;
  printf("System Status: %d\n", status);

  // 3. for文の初期化式内での変数宣言（C99の代表的な機能）
  printf("Counting: ");
  for (int i = 0; i < 3; i++)
  {
    printf("%d ", i);
  }
  printf("\n");

  /* * [レビューポイント]
   * - return 0; は正常終了をOSに伝えるための重要なサイン。
   * - 規格に沿わない main() の書き方（void main など）は避ける。
   */
  return 0;
}

// ----------------------------------------------------------------------------
/**
 * 第2章: 固定幅整数型とオブジェクト (Fixed-Width Types)
 * [学習のポイント]
 * 1. <stdint.h> によるサイズ保証された型（int32_t など）の使用
 * 2. <stdbool.h> による論理型（bool）の使用
 * 3. 変数の初期化と「マジックナンバー」の回避
 */
// ISO/IEC 9899:TC3 Committee Draft — Septermber 7, 2007 WG14/N1256 p34
#include <stdint.h>  // C99: 固定幅整数型 (int8_t, int32_t, uint64_t 等)
#include <stdbool.h> // C99: 論理型 (bool, true, false)

void chapter2(void)
{
  // 1. 仕様: int や long は環境（16/32/64bit）でサイズが変わる可能性がある。
  // 業務や通信、ファイル操作ではサイズが固定された型を使うのが「仕様書」の推奨。
  int32_t temperature = -5;   // 必ず32bit符号あり整数
  uint16_t sensor_id = 65530; // 必ず16bit符号なし整数

  // 2. C99で導入された標準的な論理型
  bool is_active = true;

  if (is_active)
  {
    printf("Sensor ID: %u, Current Temp: %d\n", sensor_id, temperature);
  }

  // 3. 型のサイズを確認する（sizeof演算子）
  // %zu はC99で導入された size_t 型専用の書式指定子
  printf("Size of int32_t: %zu bytes\n", sizeof(int32_t));
  printf("Size of uint16_t: %zu bytes\n", sizeof(uint16_t));

  /* [レビューポイント]
   * - ループカウンタ以外で単なる 'int' を使っていないか？
   * - 符号の有無 (signed/unsigned) は適切か？（負数があり得るか？）
   * - 初期化されていない変数は「未定義の値」を持つため、必ず初期化すること。
   */
}

// ----------------------------------------------------------------------------
/**
 * 第3章: 順序点と副作用 (Sequence Points & Side Effects)
 * [学習のポイント]
 * 1. 副作用（変数の更新）が完了するタイミング「順序点」を理解する。
 * 2. 1つの式の中で、同じ変数を2回以上更新してはいけない。
 * 3. 論理演算子 (&&, ||) における短絡評価と順序点。
 */
// WG14/N1256 Committee Draft — Septermber 7, 2007 ISO/IEC 9899:TC3 p79
void chapter3(void)
{
  int i = 0;

  // 1. 安全な更新
  // セミコロン (;) は順序点です。ここで全ての更新が完了します。
  i++;
  printf("Safe increment: i = %d\n", i);

  // 2. 【警告】未定義動作 (Undefined Behavior)
  // 1つの順序点（セミコロン）の間に、i を2回更新しようとしています。
  // 仕様書(6.5)違反: 実行結果はコンパイラ次第で、1にも2にもなり得ます。
  // i = i++; // 絶対に書いてはいけないコード

  // 3. 論理演算子による順序点
  // && や || は順序点です。左側が評価された直後に全ての副作用が完了します。
  int a = 0;
  if (a == 0 && (a = 5) > 0)
  {
    // && の左側 (a == 0) が真なので、右側が評価され、a に 5 が代入される。
    // これは仕様通りで安全です。
    printf("Logical AND sequence point: a = %d\n", a);
  }

  // 4. カンマ演算子による順序点
  // カンマ (,) も順序点ですが、引数の区切りのカンマとは別物なので注意。
  int x = (i = 10, i + 5);
  printf("Comma operator: x = %d, i = %d\n", x, i);

  /* [レビューポイント]
   * - i = ++i + i++; のような「パズル」のようなコードを書いていないか？
   * - 副作用を伴う式を 1行に詰め込みすぎていないか？
   * - コンパイラの警告 (ex: -Wsequence-point) を無視していないか？
   */
}

// ----------------------------------------------------------------------------
/**
 * 第4章: 制御構造とブロックスコープ (Control Flow & Block Scoping)
 * [学習のポイント]
 * 1. 変数の宣言位置の自由化（C99の大きな変更点）
 * 2. for文の初期化式内での変数宣言と、その「寿命（スコープ）」
 * 3. スコープを最小限にすることによるバグ抑制
 */
// WG14/N1256 Committee Draft — Septermber 7, 2007 ISO/IEC 9899:TC3 p143
void chapter4(void)
{
  // 1. C99では「ブロックの途中」で変数を宣言できます（Section 6.8）
  printf("--- Chapter 4: Scoping ---\n");

  int x = 10;
  printf("Global-ish x: %d\n", x);

  // 2. 新しいブロック {} を作ると、その中だけで有効な変数が作れます
  {
    // この y はこの波括弧を抜けると消滅します
    int y = 20;
    printf("Inner block y: %d\n", y);
    // 外側の x にもアクセス可能
    printf("Inner block sees x: %d\n", x);
  }
  // printf("%d", y); // 修正: ここで y を使うとコンパイルエラー（仕様通りの挙動）

  // 3. for文の初期化式内での宣言（Section 6.8.5）
  // ループ変数 i の寿命はこの for文の中だけ。ループ終了後に i が残らないのが安全。
  printf("For loop counter: ");
  for (int i = 0; i < 3; i++)
  {
    printf("%d ", i);
  }
  // printf("%d", i); // 修正: ここで i を使うとエラー。C89では使えてしまった。
  printf("\n");

  /* [レビューポイント]
   * - 変数の宣言は「使う直前」で行っているか？（C89のように関数の頭に固めない）
   * - ループ変数の寿命を適切に制限しているか？
   * - 同じ関数内で、同じ名前の変数を入れ子構造で定義（シャドウイング）していないか？
   */
}

// ----------------------------------------------------------------------------
/**
 * 第5章: ポインタと厳密な別名定義 (Pointers & Strict Aliasing)
 * [学習のポイント]
 * 1. ポインタの基本：メモリアドレスの操作
 * 2. Strict Aliasing Rule：異なる型のポインタで同じメモリを指してはいけない（例外あり）
 * 3. 未定義動作とコンパイラの最適化の関係
 */
void chapter5(void)
{
  uint32_t val = 0x12345678;

  // 1. 【NG】厳密には仕様書(6.5/7)違反
  // uint32_t の場所を float* で指し、アクセスすることは未定義動作です。
  // コンパイラは「uint32_t と float は別物だから、float を変えても
  // uint32_t は変わらないはずだ」と判断し、間違った最適化をする可能性があります。
  float *f_ptr = (float *)&val;

  // 2. 【例外】char型ポインタ (unsigned char*, char*)
  // char型は「すべての型のエイリアス（別名）」になれる特別な型です。
  // メモリの中身を1バイトずつ調査する目的には char* を使います。
  unsigned char *c_ptr = (unsigned char *)&val;

  printf("Value as bytes: ");
  for (int i = 0; i < sizeof(val); i++)
  {
    printf("%02x ", c_ptr[i]); // 安全なアクセス
  }
  printf("\n");

  /* [レビューポイント]
   * - 無理な型キャスト（(float *)&int_var 等）で値を書き換えていないか？
   * - ポインタを使う際、その指し示す先の型（Type）を尊重しているか？
   * - メモリをダンプしたい場合は char* にキャストしているか？
   */
}

// ----------------------------------------------------------------------------
/**
 * 第6章: 配列と可変長配列 (Arrays & VLA)
 * [学習のポイント]
 * 1. 静的配列：コンパイル時にサイズが決まる従来の配列。
 * 2. 可変長配列 (VLA)：実行時にサイズを決定できるC99の新機能。
 * 3. 安全性：スタックオーバーフローのリスクと、いつ VLA を避けるべきか。
 */
void chapter6(int n)
{
  // 1. C99 仕様 (Section 6.7.5.2): 実行時の変数 n を使って配列を宣言
  // スタック上にメモリが確保されます。
  int vla_array[n];

  // 2. 従来の配列（静的配列）
  int static_array[5] = {1, 2, 3, 4, 5};

  printf("VLA created with size: %d\n", n);
  for (int i = 0; i < n; i++)
  {
    vla_array[i] = i * i;
  }

  printf("Last element: %d\n", vla_array[n - 1]);

  // VLA は関数のスコープを抜けると自動的に解放されます (free不要)

  /* [レビューポイント]
   * - ループ内や巨大なサイズに対して VLA を使っていないか？
   * - 配列の境界外アクセス（Index out of bounds）をチェックしているか？
   * - サイズに 0 や負の数が渡される可能性を考慮しているか？
   */
}

// ----------------------------------------------------------------------------
/**
 * 第7章: メモリ管理と所有権 (Memory Management & Ownership)
 * [学習のポイント]
 * 1. ヒープメモリの動的確保: malloc と calloc の使い分け。
 * 2. メモリリークの防止: すべての malloc には対応する free が必要。
 * 3. 所有権の意識: 「誰が free する責任があるか」を明確にする。
 */

#include <stdlib.h> // malloc, free, exit 等に必要

// データを生成する関数（メモリの所有権を呼び出し元に譲渡する）
int32_t *create_buffer(size_t size)
{
  // calloc はメモリを確保し、かつ 0 で初期化する (安全)
  int32_t *ptr = calloc(size, sizeof(int32_t));

  if (ptr == NULL)
  {
    fprintf(stderr, "Memory allocation failed!\n");
    return NULL;
  }
  return ptr; // 呼び出し元へ所有権を渡す
}

void chapter7(void)
{
  size_t n = 5;

  // 1. メモリを確保
  int32_t *data = create_buffer(n);
  if (data == NULL)
    return;

  // 2. 使用
  for (size_t i = 0; i < n; i++)
  {
    data[i] = (int32_t)(i * 10);
    printf("data[%zu] = %d\n", i, data[i]);
  }

  // 3. 解放 (これが無いとメモリリーク)
  // C99仕様: free(NULL) は何もしないことが保証されているので、
  // 解放直後に NULL を代入する「ダングリングポインタ防止」が有効。
  free(data);
  data = NULL;

  /* [レビューポイント]
   * - malloc/calloc の戻り値が NULL かどうかチェックしているか？
   * - 関数がメモリを返している場合、その関数ドキュメントに「呼び出し側が free すること」と書いてあるか？
   * - 二重解放 (double free) のリスクはないか？
   */
}

// ----------------------------------------------------------------------------
/**
 * 第8章: 関数プロトタイプと inline (Function Prototypes & Inline)
 * [学習のポイント]
 * 1. 関数プロトタイプ: 関数を呼び出す前に「形」をコンパイラに教える。
 * 2. C99のルール: 暗黙の int 宣言の禁止（プロトタイプが必須に）。
 * 3. inline 修飾子: 関数呼び出しのオーバーヘッドを減らすヒント。
 */

// 1. 関数プロトタイプ (宣言)
// これにより、main関数の後で定義される関数を正しくチェックできる。
// C99仕様: プロトタイプがない関数の呼び出しは警告またはエラーの対象。
static inline int square(int x);
void print_result(int val);

void chapter8(void)
{
  int num = 5;

  // プロトタイプがあるおかげで、引数の型が正しいかコンパイラがチェックしてくれる
  int result = square(num);

  print_result(result);
}

// 2. inline 関数 (仕様書 6.7.4)
// 「この関数は短いから、呼び出し場所に直接コードを埋め込んで（インライン展開して）もいいよ」
// というコンパイラへのヒント。高速化が期待できる。
static inline int square(int x)
{
  return x * x;
}

// 3. 通常の関数定義
void print_result(int val)
{
  printf("The result is: %d\n", val);
}

/* [レビューポイント]
 * - すべての関数にプロトタイプ宣言があるか？
 * - ヘッダーファイル (.h) に宣言、ソースファイル (.c) に定義と分けているか？
 * - 非常に短く、かつ頻繁に呼ばれる関数に inline を検討しているか？
 */

// ----------------------------------------------------------------------------
/**
 * 第9章: 標準ライブラリ (Standard Library Essentials)
 * [学習のポイント]
 * 1. snprintf: sprintf に代わる安全な文字列生成。
 * 2. <stdint.h> と <inttypes.h>: 移植性の高い入出力。
 * 3. 境界チェック: ライブラリ関数を「安全」に使う作法。
 */
#include <inttypes.h> // C99: 固定幅整数を printf/scanf で扱うためのマクロ

void chapter9(void)
{
  // 1. 安全な文字列操作 (snprintf)
  // sprintf はバッファサイズを無視するため危険。snprintf はサイズを指定できる。
  char buffer[20];
  const char *name = "C99_Beginner_User";

  // 文字列がバッファ(20バイト)に収まるように書き込む。超える分は切り捨てられ、
  // 最後に必ず '\0' を入れてくれる。
  int written = snprintf(buffer, sizeof(buffer), "Hello, %s!", name);

  printf("Buffer: %s\n", buffer);
  if (written >= (int)sizeof(buffer))
  {
    printf("(Warning: String was truncated!)\n");
  }

  // 2. 固定幅整数の入出力 (inttypes.h)
  // 64bit整数を printf で出すとき、%lld か %ld か迷う必要はありません。
  uint64_t big_val = 123456789012345ULL;
  printf("Big Value: %" PRIu64 "\n", big_val); // PRIu64 が適切な書式(lu等)に置換される

  // 3. 便利な標準関数
  double val = -10.5;
  // <math.h> を含めれば、C99では float用の fabsf() や long double用の fabsl() も使えます。
}

// ----------------------------------------------------------------------------
/**
 * 第10章: プリプロセッサとマクロ (Preprocessor & Macros)
 * [学習のポイント]
 * 1. 可変引数マクロ: デバッグログの実装（C99の新機能）。
 * 2. マクロの安全な書き方: カッコ () による保護。
 * 3. インライン関数（第8章）との使い分け。
 */

// 1. C99 可変引数マクロ (Section 6.10.3)
// __VA_ARGS__ を使うことで、printf のように任意の数の引数を受け取れる。
// ファイル名 (__FILE__) や行番号 (__LINE__) と組み合わせるとデバッグに強力。
#define LOG_DEBUG(fmt, ...) \
  printf("[DEBUG] %s:%d: " fmt "\n", __FILE__, __LINE__, __VA_ARGS__)

// 2. マクロの罠とカッコの重要性
// 悪い例: #define SQUARE(x) x * x
// 良い例: すべての引数と全体をカッコで囲む
#define SAFE_SQUARE(x) ((x) * (x))

int chapter10(void)
{
  int val = 5;

  // 3. マクロの使用例
  LOG_DEBUG("Value is %d, process starting...", val);

  // 4. マクロの副作用（第3章の復習）
  // マクロは「置換」なので、SAFE_SQUARE(val++) と書くと
  // ((val++) * (val++)) と展開され、未定義動作になる。
  // レビューポイント: 引数に副作用のある式を渡さないこと！
  int result = SAFE_SQUARE(val + 1);
  printf("Safe Square (5+1): %d\n", result);

  return 0;
}