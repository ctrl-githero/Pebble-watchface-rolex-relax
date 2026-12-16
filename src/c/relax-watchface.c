/* ------------------------------------------------------------------
 * Relax — 恶搞劳力士真表风表盘 (A 款) — v14
 *
 * 白色表盘 + 狗牙圈 + 黑色平头时分针（宽蓝嵌条）+ 蓝色细直杆秒针 + 3 点位日期窗
 * 盘面文字按用户提供的淘宝实物图绘制（恶搞文字，非原厂 logo）：
 *   蓝色折断角皇冠图片（resources/images/crown.png，预缩放到 40×31，背景纯白）
 *   + ROLEX（带手写划线）RELAX（Caveat 手写体）/ Life is a fucking movie
 * 标语和 RELAX 用 Caveat 手写体（resources/fonts/slogan.ttf，子集化到
 * 标语 + RELAX 所需字符；RELAX 用 FONT_RELAX_16（v14 再小一号）。
 *
 * v13 改动：
 *   - 设置页加保存按钮：config.json 每节末尾加
 *     {"type": "submit", "defaultValue": "保存 / Save"}，点按即关
 *     webview、Clay 的 webviewclosed 回传完整设置 JSON、写
 *     localStorage、发到手表。之前没有 submit，所以填完无法保存。
 *   - RELAX 改小：Caveat 字号 20 → 18（cap 高 11px，与 ROLEX 的
 *     GOTHIC_18_BOLD 相当），用独立资源 FONT_RELAX_18。
 *   - 刻度改回方形边线内、等角度分：方形屏上刻度用射线打到圆角
 *     矩形边上（复用 tangent 的 angle_to_rounded_rect_edge 算法；
 *     v10 的 rounded_rect_ray_dist 已含四角投影到圆角弧上这一步，
 *     v12 的圆形刻度把它丢掉了）。刻度外端顶到方形边线（不超出），
 *     内端 7px（小刻纹）/ 12–16px（时刻长条）。圆形屏刻度不动。
 *   - 皇冠右断角短桩再延长（v12 的延长不够）：短桩从 y~55 延到
 *     y~44，碎片再抬高 20px，断口间隙仍清晰。
 *   - 方形四角圆角再改小：12px → 10px（Time 2 上）；刻度矩形的
 *     圆角与表盘边线用同一个半径值。
 *   - 天气功能彻底拿掉：代码 + 设置开关 + 显示全部去掉（按 91 Dub
 *     的拆除清单）；capabilities 去掉 "location"，改加 "health"。
 *   - 正式版底部读数改为心率：底部正中、标语正下方，红心 + 数字
 *     一行居中。心率取手表本地
 *     缓存值（health_service_peek_current_value，每分钟刷新），
 *     不需要 JS、不需要 AppMessage。无读数时
 *     显示占位 72（模拟器校对用）。6 点钟时刻标记省略。
 *   - 标语居中已核实：v12 截图实测标语包围盒中心 x=100.5，屏幕
 *     中心 x=100，居中（0.5px 为字形取整误差），v13 不改位置。
 *
 * v14 改动（用户反馈 2026-11-30）：
 *   - 心率去爱心：底部读数纯文字 "95 BPM"，居中；模拟器占位 95。
 *   - 皇冠断口更深、悬空碎片更歪（约 40°，比用户手绘更歪）。
 *   - 6 点刻度恢复：方屏缩短版（落在 BPM 行下方），圆屏无空间省略。
 *   - 冗余的外部数据功能彻底拿掉：设置项、JS 拉取、C 端残留全部删除。
 *     新增秒针显示开关（默认开），关掉时不画秒针且 tick 改按分钟。
 *   - 皇冠 + ROLEX + RELAX 整体上移 3px；RELAX 再小一号（16px）。
 *   - 星期左移 8px；日期窗与星期关于表盘中轴对称。
 *   - 表针嵌条再细（inlay_hw 2 → 1），针总宽不变。
 *   - 配色方案（成套）：一个方案同时改皇冠、ROLEX、RELAX、标语、
 *     表针嵌条、秒针。蓝（默认）/ 金 / 红 / 绿；金色用最接近的
 *     GColorChromeYellow (255,170,0)。皇冠按配色预生成 4 张位图。
 *   - 标语下移 10px。
 *
 * v15 改动：皇冠样式设置（破碎款/完整版），圆屏 BPM 隐藏。
 * v16 改动：破碎款皇冠碎片球改回原尖顶大小、碎片拉开 8px、
 *   图左右对称扩到 40×31，尖顶 x=19。
 *
 * v18 改动（用户反馈 2026-11-30）：
 *   - 破碎款皇冠碎片按用户参考图重做：碎片改成整根右尖、又长又细
 *     的尖刺，球在下端（远端），断口（宽端）在上端、朝向残桩，整体
 *     斜向右下方（轴线与竖直方向约 30°）；两边断口是同一刀切出来的
 *     （先切、再把碎片旋转 131°，断口互补匹配）。图仍是 40×31，
 *     尖顶 x=20（实测 19.92，图几何中心 20）。
 *   - 星期和日期往回挪半个字符宽：偏移 23 → 18（M=10px，半个 5px）。
 *   - 配色加深（提高辨识度）：绿 GColorGreen (0,255,0) → GColorDarkGreen
 *     (0,85,0)；红 GColorRed (255,0,0) → GColorDarkCandyAppleRed (170,0,0)；
 *     金 GColorChromeYellow (255,170,0) → GColorOrange (255,85,0)。
 *     皇冠位图同步换成新色值；蓝不变。
 *   - v18b：金色太橙，改成 GColorWindsorTan (170,85,0)（更棕的深金）。
 *   - 表针立体感：时分针加 1px 暗色偏移阴影（下移右移 1px、深灰、
 *     先画）+ 1px 浅色高光边（-perp 侧内 1px、浅灰），嵌条和中心 pin
 *     不变；秒针（半宽 1）不动。
 *   - 3 点 9 点刻度加回来：做成短刻度，内端停在日期框/星期文字的
 *     外沿之外 4px，不压住它们（像刻度被窗口截断）。
 *   - 标语中文支持：标语文本含非 ASCII 字符（中文）时改用系统字体
 *     GOTHIC_18_BOLD 画（Caveat 子集没有中文字；固件自带系统字体
 *     也没有中文，中文靠中文语言包——语言包把中文字做到系统字体
 *     里，没装语言包的手表上中文仍显示不出来；模拟器没有语言包，
 *     只能验证切换逻辑，不能验证中文显示）。纯英文继续用 Caveat。
 *
 * 布局：
 *   - Round 2 / Round（圆形屏）：干净布局，信息对称摆放。
 *   - Time 2 / 其他长方形屏：白色表盘铺满全屏，刻度沿方形边框走。
 *   - 心率无读数时显示占位 "95 BPM"（模拟器校对用）。
 *
 * 星期用英文三字母缩写（SUN/MON/TUE/WED/THU/FRI/SAT），用系统字体绘制。
 * ------------------------------------------------------------------ */

#include <pebble.h>
#include "message_keys.auto.h"

/* 配色方案（v14，成套）：0 蓝（默认）/ 1 金 / 2 红 / 3 绿。
 * 一个方案同时改：皇冠（位图）、ROLEX、RELAX、标语、
 * 表针嵌条、秒针。v18 配色加深（提高辨识度）：金用 GColorOrange
 * (255,85,0)；红用 GColorDarkCandyAppleRed (170,0,0)；绿用
 * GColorDarkGreen (0,85,0)。v18b 金色改 GColorWindsorTan (170,85,0)。
 * 皇冠位图用同样的 RGB 值预生成。 */
#define COLOR_SCHEME_BLUE 0
#define COLOR_SCHEME_GOLD 1
#define COLOR_SCHEME_RED 2
#define COLOR_SCHEME_GREEN 3

/* 皇冠样式（v15）：0 破碎款（默认，右尖断开、碎片飘在右边）/
 * 1 完整版（5 个尖都完整，无碎片）。样式与配色方案组合决定
 * 皇冠位图：4 色 × 2 款 = 8 张。 */
#define LOGO_STYLE_BROKEN 0
#define LOGO_STYLE_COMPLETE 1

/* 持久化设置（v14：秒针开关 + 配色方案；v15 加皇冠样式；
 * v17 加标语开关）。
 * 注意：logo_style 必须放在 struct 末尾——v14 存的是 8 字节
 * （color_scheme + show_second），旧数据读进新 struct 时只覆盖
 * 前 8 字节，logo_style 保持初始化时的默认值（破碎款）。
 * 同理 show_slogan 放末尾：v16 存 12 字节，旧数据读进来时
 * show_slogan 保持默认值 1（显示）。 */
#define SETTINGS_KEY 100
typedef struct {
  int32_t color_scheme;  /* 0 蓝 / 1 金 / 2 红 / 3 绿 */
  int32_t show_second;   /* 1 显示秒针 / 0 隐藏（按分钟刷新，省电） */
  int32_t logo_style;    /* 0 破碎款 / 1 完整版 */
  int32_t show_slogan;   /* 1 显示标语 / 0 隐藏标语（v17） */
} Settings;
static Settings s_settings = { COLOR_SCHEME_BLUE, 1, LOGO_STYLE_BROKEN, 1 };

/* 自定义标语文本（v17）：单独存 persist key 101（字符串），
 * 不进 Settings 结构体。默认 "Life is a fucking movie"。 */
#define SLOGAN_KEY 101
#define SLOGAN_MAX_LEN 64
static char s_slogan_text[SLOGAN_MAX_LEN] = "Life is a fucking movie";

static GColor scheme_color(int scheme) {
  switch (scheme) {
    case COLOR_SCHEME_GOLD: return GColorWindsorTan;
    case COLOR_SCHEME_RED: return GColorDarkCandyAppleRed;
    case COLOR_SCHEME_GREEN: return GColorDarkGreen;
    default: return GColorBlue;
  }
}

/* 皇冠位图按配色方案 + 皇冠样式选（v15）：4 色 × 2 款 = 8 张。
 * 破碎款：crown.png（蓝，默认）/ crown-gold / crown-red / crown-green；
 * 完整版：crown-blue-full / crown-gold-full / crown-red-full /
 * crown-green-full。 */


static uint32_t scheme_crown_resource(int scheme, int style) {
#ifdef PBL_ROUND
  /* v1.1 PR2: crown scaled -2% (39x30 pre-scaled bitmaps) */
  if (style == LOGO_STYLE_COMPLETE) {
    switch (scheme) {
      case COLOR_SCHEME_GOLD: return RESOURCE_ID_IMAGE_CROWN_GOLD_FULL_SM;
      case COLOR_SCHEME_RED: return RESOURCE_ID_IMAGE_CROWN_RED_FULL_SM;
      case COLOR_SCHEME_GREEN: return RESOURCE_ID_IMAGE_CROWN_GREEN_FULL_SM;
      default: return RESOURCE_ID_IMAGE_CROWN_BLUE_FULL_SM;
    }
  }
  switch (scheme) {
    case COLOR_SCHEME_GOLD: return RESOURCE_ID_IMAGE_CROWN_GOLD_SM;
    case COLOR_SCHEME_RED: return RESOURCE_ID_IMAGE_CROWN_RED_SM;
    case COLOR_SCHEME_GREEN: return RESOURCE_ID_IMAGE_CROWN_GREEN_SM;
    default: return RESOURCE_ID_IMAGE_CROWN_SM;
  }
#else
  if (style == LOGO_STYLE_COMPLETE) {
    switch (scheme) {
      case COLOR_SCHEME_GOLD: return RESOURCE_ID_IMAGE_CROWN_GOLD_FULL;
      case COLOR_SCHEME_RED: return RESOURCE_ID_IMAGE_CROWN_RED_FULL;
      case COLOR_SCHEME_GREEN: return RESOURCE_ID_IMAGE_CROWN_GREEN_FULL;
      default: return RESOURCE_ID_IMAGE_CROWN_BLUE_FULL;
    }
  }
  switch (scheme) {
    case COLOR_SCHEME_GOLD: return RESOURCE_ID_IMAGE_CROWN_GOLD;
    case COLOR_SCHEME_RED: return RESOURCE_ID_IMAGE_CROWN_RED;
    case COLOR_SCHEME_GREEN: return RESOURCE_ID_IMAGE_CROWN_GREEN;
    default: return RESOURCE_ID_IMAGE_CROWN;
  }
#endif
}

static Window *s_main_window;
static Layer *s_dial_layer;
static GFont s_slogan_font;
static GFont s_relax_font;
static GBitmap *s_crown_bitmap;

static struct tm s_now;

/* 心率（真机 health service 缓存值；<= 0 表示无读数，显示占位） */
static struct {
  int hr_bpm;
} s_data = { 0 };

/* ---------------- 几何小工具 ---------------- */

static int32_t deg_to_trig(int deg) {
  return (int32_t)TRIG_MAX_ANGLE * deg / 360;
}

/* 以 center 为原点、angle_trig 为方向（0 = 12 点方向）、dist 为距离的点 */
static GPoint polar(GPoint center, int32_t angle_trig, int dist) {
  int32_t s = sin_lookup(angle_trig);
  int32_t c = cos_lookup(angle_trig);
  return GPoint(center.x + (int16_t)(s * dist / TRIG_MAX_ANGLE),
                center.y - (int16_t)(c * dist / TRIG_MAX_ANGLE));
}

/* 长方形屏：沿 angle_trig 方向从 center 出发，到内收 inset 的矩形
 * 边框（半宽 hx、半高 hy）的距离。0 = 12 点方向，与 polar() 一致。 */
static int rect_ray_dist(int32_t angle_trig, int hx, int hy) {
  int32_t s = sin_lookup(angle_trig);
  int32_t c = cos_lookup(angle_trig);
  int32_t t = 1 << 30;
  if (s > 0) {
    int32_t tx = (int32_t)hx * TRIG_MAX_ANGLE / s;
    if (tx < t) t = tx;
  } else if (s < 0) {
    int32_t tx = (int32_t)hx * TRIG_MAX_ANGLE / (-s);
    if (tx < t) t = tx;
  }
  if (c > 0) {
    int32_t ty = (int32_t)hy * TRIG_MAX_ANGLE / c;
    if (ty < t) t = ty;
  } else if (c < 0) {
    int32_t ty = (int32_t)hy * TRIG_MAX_ANGLE / (-c);
    if (ty < t) t = ty;
  }
  return (int)t;
}

/* 整数开平方（牛顿法），供圆角矩形射线求交用 */
static int32_t isqrt32(int32_t x) {
  if (x <= 0) return 0;
  int32_t r = x;
  int32_t y = (r + 1) / 2;
  while (y < r) { r = y; y = (r + x / r) / 2; }
  return r;
}

/* 长方形屏：沿 angle_trig 方向到圆角矩形边框（半宽 hx、半高 hy、
 * 圆角半径 r）的距离。射线先打到尖角矩形边框，若落点在角落方块内，
 * 则实际打到该角的四分之一圆弧上（解圆交点，取近侧根）。r=0 时
 * 退化成 rect_ray_dist。——即 tangent 的 angle_to_rounded_rect_edge
 * 算法（MIT），v10 已有此实现，v13 从 v10 恢复。 */
static int rounded_rect_ray_dist(int32_t angle_trig, int hx, int hy, int r) {
  int t = rect_ray_dist(angle_trig, hx, hy);
  if (r <= 0) return t;
  int32_t s = sin_lookup(angle_trig);
  int32_t c = cos_lookup(angle_trig);
  int32_t px = s * t / TRIG_MAX_ANGLE;
  int32_t py = -c * t / TRIG_MAX_ANGLE;
  int32_t ax = px < 0 ? -px : px;
  int32_t ay = py < 0 ? -py : py;
  if (ax <= hx - r || ay <= hy - r) return t; /* 打到直边上 */
  int32_t kx = (px < 0 ? -(hx - r) : (hx - r));
  int32_t ky = (py < 0 ? -(hy - r) : (hy - r));
  int32_t dk = (s * kx - c * ky) / TRIG_MAX_ANGLE;
  int32_t disc = dk * dk - (kx * kx + ky * ky) + r * r;
  if (disc < 0) return t;
  int32_t t_arc = dk - isqrt32(disc);
  if (t_arc > 0 && t_arc < t) return (int)t_arc;
  return t;
}

/* 圆角矩形描边：4 条直边 + 4 段圆弧（每段 6 个线段逼近，15° 一段，
 * 半径 10px 时 sagitta 约 0.03px，肉眼看不出折线）。只用于长方形屏。 */
static void draw_rounded_rect_outline(GContext *ctx, GRect rect, int radius) {
  int x0 = rect.origin.x, y0 = rect.origin.y;
  int x1 = x0 + rect.size.w, y1 = y0 + rect.size.h;
  int r = radius;
  if (r < 0) r = 0;
  if (r > rect.size.w / 2) r = rect.size.w / 2;
  if (r > rect.size.h / 2) r = rect.size.h / 2;
  graphics_draw_line(ctx, GPoint(x0 + r, y0), GPoint(x1 - r, y0));
  graphics_draw_line(ctx, GPoint(x1, y0 + r), GPoint(x1, y1 - r));
  graphics_draw_line(ctx, GPoint(x1 - r, y1), GPoint(x0 + r, y1));
  graphics_draw_line(ctx, GPoint(x0, y1 - r), GPoint(x0, y0 + r));
  GPoint cs[4] = {
    GPoint(x1 - r, y0 + r), GPoint(x1 - r, y1 - r),
    GPoint(x0 + r, y1 - r), GPoint(x0 + r, y0 + r)
  };
  int start_deg[4] = { 0, 90, 180, 270 };
  for (int k = 0; k < 4; k++) {
    GPoint prev = polar(cs[k], deg_to_trig(start_deg[k]), r);
    for (int s = 1; s <= 6; s++) {
      GPoint p = polar(cs[k], deg_to_trig(start_deg[k] + s * 15), r);
      graphics_draw_line(ctx, prev, p);
      prev = p;
    }
  }
}

/* 倒角短棒：从 inner 到 outer、半宽 hw 的矩形，四个角各切 45°。
 * 切角 c 取 min(chamfer, hw)，保证切角始终是 45°（c 不小于半宽时
 * 退化成六边形、两端成尖）。 */
static void draw_chamfered_bar(GContext *ctx, GPoint center, int32_t angle_trig,
                                int inner, int outer, int hw, int chamfer) {
  int c = chamfer < hw ? chamfer : hw;
  int len = outer - inner;
  GPoint p_in = polar(center, angle_trig, inner);
  int32_t s = sin_lookup(angle_trig);
  int32_t co = cos_lookup(angle_trig);
  int32_t sp = sin_lookup(angle_trig + TRIG_MAX_ANGLE / 4);
  int32_t cp = cos_lookup(angle_trig + TRIG_MAX_ANGLE / 4);
  /* (du, dv)：du 沿 tick 方向、dv 垂直方向，均以 p_in 为基准 */
  int du[8], dv[8], n;
  if (c < hw) {
    n = 8;
    du[0] = 0;       dv[0] = hw - c;
    du[1] = c;       dv[1] = hw;
    du[2] = len - c; dv[2] = hw;
    du[3] = len;     dv[3] = hw - c;
    du[4] = len;     dv[4] = -(hw - c);
    du[5] = len - c; dv[5] = -hw;
    du[6] = c;       dv[6] = -hw;
    du[7] = 0;       dv[7] = -(hw - c);
  } else {
    n = 6;
    du[0] = 0;       dv[0] = 0;
    du[1] = c;       dv[1] = hw;
    du[2] = len - c; dv[2] = hw;
    du[3] = len;     dv[3] = 0;
    du[4] = len - c; dv[4] = -hw;
    du[5] = c;       dv[5] = -hw;
  }
  GPoint pts[8];
  for (int k = 0; k < n; k++) {
    pts[k] = GPoint(p_in.x + (int16_t)((s * du[k] + sp * dv[k]) / TRIG_MAX_ANGLE),
                    p_in.y - (int16_t)((co * du[k] + cp * dv[k]) / TRIG_MAX_ANGLE));
  }
  GPathInfo info = { .num_points = (uint16_t)n, .points = pts };
  GPath *path = gpath_create(&info);
  gpath_draw_filled(ctx, path);
  gpath_destroy(path);
}

static void draw_text_centered(GContext *ctx, const char *text, GFont font,
                               int cx, int cy, int w, int h, GColor color) {
  graphics_context_set_text_color(ctx, color);
  graphics_draw_text(ctx, text, font, GRect(cx - w / 2, cy - h / 2, w, h),
                     GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}

/* 标语是否含非 ASCII 字符（v18）：文本里有字节 >= 0x80 即含
 * 非 ASCII（中文是多字节 UTF-8，每字节都 >= 0x80）。含中文时
 * 标语改用系统字体画（见 update_proc 的标语段）。 */
static bool slogan_has_non_ascii(const char *text) {
  for (const char *p = text; *p; p++) {
    if ((unsigned char)*p >= 0x80) return true;
  }
  return false;
}

/* 平头表针（baton 式）：黑色扁平针身，末端平齐，带短尾；正中一条
 * 较细的配色嵌条（inlay_hw 为嵌条半宽，v14 由 2 改 1，针总宽不变，
 * 黑边相应加宽），嵌条两头各留一段黑色（针尖留黑 tip_black、针根
 * 留黑，从中心起 base_black 处才开始）。inlay_hw = 0 表示不画嵌条。
 * inlay_color 为配色方案色（皇冠/ROLEX/RELAX/标语/秒针同色）。 */
static void draw_hand(GContext *ctx, GPoint center, int32_t angle_trig,
                      int length, int half_width, int tail, GColor color,
                      GColor inlay_color,
                      int inlay_hw, int tip_black, int base_black) {
  int32_t perp = angle_trig + TRIG_MAX_ANGLE / 4;
  int16_t px = (int16_t)(sin_lookup(perp) * half_width / TRIG_MAX_ANGLE);
  int16_t py = (int16_t)(cos_lookup(perp) * half_width / TRIG_MAX_ANGLE);
  GPoint tip = polar(center, angle_trig, length);
  GPoint tail_pt = polar(center, angle_trig, -tail);
  GPoint pts[4] = {
    GPoint(tip.x + px, tip.y - py),
    GPoint(tip.x - px, tip.y + py),
    GPoint(tail_pt.x - px, tail_pt.y + py),
    GPoint(tail_pt.x + px, tail_pt.y - py),
  };
  /* 立体感（v18）：时分针加 1px 暗色偏移阴影 + 1px 浅色高光边。
   * 阴影：针身多边形整体下移 1px、右移 1px，深灰，先画（黑针身
   * 盖住重叠部分，只留右下 1px 暗边）；高光：沿针身一侧（-perp 侧）
   * 内 1px 处画 1px 浅灰线，范围与嵌条一致（base_black 到
   * length-tip_black），针尖保持纯黑。只对半宽 > 1 的针（时分针）
   * 做；秒针（半宽 1，走下面的细线分支）不动。 */
  if (half_width > 1) {
    GPoint spts[4];
    for (int k = 0; k < 4; k++) {
      spts[k] = GPoint(pts[k].x + 1, pts[k].y + 1);
    }
    GPathInfo sinfo = { .num_points = 4, .points = spts };
    GPath *spath = gpath_create(&sinfo);
    graphics_context_set_fill_color(ctx, GColorDarkGray);
    gpath_draw_filled(ctx, spath);
    gpath_destroy(spath);
  }
  GPathInfo info = { .num_points = 4, .points = pts };
  GPath *path = gpath_create(&info);
  graphics_context_set_fill_color(ctx, color);
  gpath_draw_filled(ctx, path);
  gpath_destroy(path);
  if (half_width > 1) {
    int16_t hpx = (int16_t)(sin_lookup(perp) * (half_width - 1) / TRIG_MAX_ANGLE);
    int16_t hpy = (int16_t)(cos_lookup(perp) * (half_width - 1) / TRIG_MAX_ANGLE);
    GPoint h0 = polar(center, angle_trig, base_black);
    GPoint h1 = polar(center, angle_trig, length - tip_black);
    graphics_context_set_stroke_color(ctx, GColorLightGray);
    graphics_draw_line(ctx, GPoint(h0.x - hpx, h0.y + hpy),
                       GPoint(h1.x - hpx, h1.y + hpy));
  }
  if (half_width <= 1) {
    /* 太细的针身填不满多边形：half_width=1 时整数截断后 px/py
     * 均为 0，多边形退化成线、什么都画不出来（秒针一直不可见的
     * 原因）。直接画 1px 细线代替。 */
    graphics_context_set_stroke_color(ctx, color);
    graphics_draw_line(ctx, tail_pt, tip);
    return;
  }
  if (inlay_hw > 0) {
    /* 配色嵌条：沿针身方向的矩形，从 base_black 到 length-tip_black，
     * 半宽 inlay_hw。v14 嵌条再细（inlay_hw 2 → 1，约 2px 宽）。
     * 注意：sin/cos 查找表乘以小半宽再整除会向零截断（inlay_hw=2
     * 时常被削成 1px），这里用四舍五入，保证嵌条有约 2px 宽。 */
    int32_t is = sin_lookup(perp), ic = cos_lookup(perp);
    int16_t ipx = (int16_t)((is * inlay_hw +
        (is >= 0 ? TRIG_MAX_ANGLE / 2 : -TRIG_MAX_ANGLE / 2)) / TRIG_MAX_ANGLE);
    int16_t ipy = (int16_t)((ic * inlay_hw +
        (ic >= 0 ? TRIG_MAX_ANGLE / 2 : -TRIG_MAX_ANGLE / 2)) / TRIG_MAX_ANGLE);
    GPoint i0 = polar(center, angle_trig, base_black);
    GPoint i1 = polar(center, angle_trig, length - tip_black);
    GPoint ipts[4] = {
      GPoint(i1.x + ipx, i1.y - ipy),
      GPoint(i1.x - ipx, i1.y + ipy),
      GPoint(i0.x - ipx, i0.y + ipy),
      GPoint(i0.x + ipx, i0.y - ipy),
    };
    GPathInfo iinfo = { .num_points = 4, .points = ipts };
    GPath *ipath = gpath_create(&iinfo);
    graphics_context_set_fill_color(ctx, inlay_color);
    gpath_draw_filled(ctx, ipath);
    gpath_destroy(ipath);
  }
}

/* ---------------- 表盘绘制 ---------------- */

static void dial_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  int w = bounds.size.w, h = bounds.size.h;
  GPoint center = GPoint(w / 2, h / 2);
  /* v1.2: round dial expands to screen edge (no black outer ring;
   * PR2 already has a physical black bezel). Emery unchanged. */
  int R = (w < h ? w : h) / 2 - (PBL_IF_ROUND_ELSE(1, 4));
  /* 方形屏框线圆角半径：v13 再改小到 10px（Time 2 上；其他方形屏
   * 按 R 等比缩放）。刻度矩形的圆角与表盘边线用同一个半径值，
   * 避免两弧各画各的。 */
  int corner_r = R * 10 / 96;
  bool is_round = PBL_IF_ROUND_ELSE(true, false);
  /* 配色方案色（v14）：皇冠/ROLEX/RELAX/标语/表针嵌条/秒针同色 */
  GColor accent = scheme_color(s_settings.color_scheme);

  /* 底部读数（心率）纵坐标：标语下方、底部框线上方
   * （Time 2 上约 y=205）。只在有心率
   * 传感器的平台上算（aplite 没有 PBL_HEALTH，不显示心率）。 */
#ifdef PBL_HEALTH
  int inner_bottom = is_round ? (center.y + R - 7)
                              : (center.y + (h / 2 - 4) - 7);
  /* v14b：方表 BPM 上移 10px，圆表不动（is_round 时不减）。 */
  int hr_y = inner_bottom - 12 - (is_round ? 0 : 10);
#endif

  /* 长方形屏：白色表盘铺满全屏 */
  if (!is_round) {
    graphics_context_set_fill_color(ctx, GColorWhite);
    graphics_fill_rect(ctx, bounds, 0, GCornersAll);
  }

  if (is_round) {
    /* v1.2: no black outer ring. White dial fills to the screen edge;
     * fluted ticks sit at the very edge, no black circles drawn.
     * PR2's physical black bezel already frames the dial. */
    graphics_context_set_fill_color(ctx, GColorWhite);
    graphics_fill_circle(ctx, center, R);
    for (int i = 0; i < 60; i++) {
      int32_t a = deg_to_trig(i * 6);
      graphics_context_set_stroke_color(ctx,
          (i % 2 == 0) ? GColorLightGray : GColorDarkGray);
      graphics_draw_line(ctx, polar(center, a, R - 6), polar(center, a, R));
    }
    graphics_context_set_fill_color(ctx, GColorWhite);
    graphics_fill_circle(ctx, center, R - 7);
  } else {
    /* 方形刻度：60 道分钟刻纹，等角度（每 6°）射线打到圆角矩形
     * 边上，刻度贴在方形边线内、外端顶到边线（不超出），内端 7px。
     * 每道是 45° 切角的多边形（切角 1px，两端成尖）。 */
    int hx = w / 2 - 4, hy = h / 2 - 4;
    for (int i = 0; i < 60; i++) {
      int32_t a = deg_to_trig(i * 6);
      int t = rounded_rect_ray_dist(a, hx, hy, corner_r);
      graphics_context_set_fill_color(ctx,
          (i % 2 == 0) ? GColorLightGray : GColorDarkGray);
      draw_chamfered_bar(ctx, center, a, t - 7, t, 1, 1);
    }
    /* 方形边框线（对应圆形屏狗牙圈的内外两道圆圈），四角倒圆角 */
    graphics_context_set_stroke_color(ctx, GColorBlack);
    draw_rounded_rect_outline(ctx, GRect(center.x - hx, center.y - hy,
                                         hx * 2, hy * 2), corner_r);
    draw_rounded_rect_outline(ctx, GRect(center.x - hx + 7, center.y - hy + 7,
                                         hx * 2 - 14, hy * 2 - 14),
                              corner_r - 7 > 0 ? corner_r - 7 : 0);
  }

  /* 时标：12 根长条 baton，各 30° 等角度排布。方形屏上时标外端顶到
   * 方形边线（射线打到圆角矩形边上），内端 12/16px；圆形屏上落在
   * 固定半径 R 的圆上。12 点更长更粗。6 点恢复：方屏缩短版（内端
   * t-10，落在 BPM 行下方）。v17：圆屏也恢复 6 点，但只在有空间时
   * 画——6 点标记内端在 center.y + R - 26，标语框底边在
   * center.y + R*30/100 + 48，内端须在标语框底边之下才不撞标语。
   * gabbro（R=126）有 13px 空隙，chalk（R=86）会撞上，仍省略。
   * v18：3 点 9 点刻度加回来，但做成短刻度、内端停在日期框/
   * 星期文字外沿之外 4px，不压住它们（像刻度被窗口截断）。
   * 3 点：内端 = 日期框右沿 + 4px；9 点：内端 = 星期文字左沿
   * （按最宽的 WED、半宽 14px 计）+ 4px。空间不够时（chalk：
   * 内端 >= 外端）省略。 */
  bool round_6_ok = (R - 26) >= (R * 30 / 100 + 50);
  for (int i = 0; i < 12; i++) {
    if (i == 3 || i == 9) {
      int inner3 = (i == 3) ? (R * 67 / 100 + 22) : (R * 52 / 100 + 36);
      int outer3;
      if (is_round) {
        outer3 = R - 10;
      } else {
        outer3 = rounded_rect_ray_dist(deg_to_trig(i * 30), w / 2 - 4,
                                       h / 2 - 4, corner_r);
      }
      if (inner3 >= outer3) continue;
      graphics_context_set_fill_color(ctx, GColorBlack);
      draw_chamfered_bar(ctx, center, deg_to_trig(i * 30), inner3, outer3, 3, 2);
      continue;
    }
    if (i == 6 && is_round && !round_6_ok) continue;
    int32_t a = deg_to_trig(i * 30);
    int inner, outer, hw;
    if (is_round) {
      inner = (i % 3 == 0) ? R - 26 : R - 22;
      outer = R - 10;
    } else {
      int t = rounded_rect_ray_dist(a, w / 2 - 4, h / 2 - 4, corner_r);
      outer = t;
      inner = (i == 6) ? t - 10 : ((i % 3 == 0) ? t - 16 : t - 12);
    }
    hw = (i % 3 == 0) ? 3 : 2;
    graphics_context_set_fill_color(ctx, GColorBlack);
    draw_chamfered_bar(ctx, center, a, inner, outer, hw, 2);
  }

  /* 星期（英文三字母缩写），9 点钟方向。
   * v17：再往左挪 1.5 个 M 字符宽。M 在星期字体 GOTHIC_18_BOLD 里
   * 实测墨宽 10px（v16 截图 emery/gabbro 一致），1.5×M = 15px；
   * 原来偏移 8px，现改 23px（8+15）。日期窗同步往右挪，保持
   * 关于表盘中轴对称。
   * v18：太靠边了，往回挪半个字符宽（半个 M = 5px），偏移 23 → 18。 */
  static const char *WEEKDAYS[7] = {
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"
  };
  draw_text_centered(ctx, WEEKDAYS[s_now.tm_wday],
                     fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
                     center.x - R * 52 / 100 - 18
#ifdef PBL_ROUND
                     + 5  /* v1.1 PR2: weekday right 5px (Jay 2026-12-15) */
#endif
                     , center.y, 44, 20, GColorBlack);

  /* 皇冠：折断角图片（已预先缩放到 40×31 显示尺寸；按配色方案
   * 预生成 4 张：crown.png（蓝）/ crown-gold.png / crown-red.png /
   * crown-green.png，C 端按方案切换资源；纯单一配色，调色板里本来
   * 就有，转出来是一整块纯色；背景填纯白 GColorWhite，跟表盘底色
   * 一致——PBI 没有透明通道，透明像素转出来会变黑。注意：
   * graphics_draw_bitmap_in_rect 不缩放，图片必须预先缩放到显示
   * 尺寸再做资源。
   * 位置：本体下移 4px；中线以图内中间尖顶为准——尖顶在图内 x=20
   * （v18 实测球心质心 19.92，图几何中心 20），绘制 x = center.x - 20，
   * 让尖顶落在表盘中心线上。底边在 ROLEX 上方。皇冠组整体上移
   * up（Time 2 上 20px，其他屏按 R 等比）+ v14 再上移 3px。
   * v14 皇冠：断口更深（短桩削到只剩残桩）、碎片旋转约 40°（比用户
   * 手绘更歪），按配色预生成 4 张位图（C 端按方案切换资源）。
   * v16 皇冠：碎片球改回原尖顶大小（v15 膨胀过头）、碎片与皇冠
   * 拉开约 8px；图左右对称扩到 40×31（各加 5px），尖顶 x 由 14
   * 改 19，绘制宽由 30 改 40。
   * v18 皇冠：碎片按用户参考图重做——整根右尖、又长又细的尖刺，
   * 球在下端（远端），断口（宽端）在上端、朝向残桩，整体斜向右下
   * 方（轴线与竖直方向约 30°）；两边断口是同一刀切出来的（先切、
   * 再把碎片旋转 131°，断口互补匹配）；碎片茎干在高分辨率下加粗
   * 约 10px/侧（保证 20 倍缩小后仍有 ~2px 可见的茎），球和断口
   * 不加粗。图仍是 40×31，尖顶 x 由 19 改 20（实测 19.92）。
   * 完整版皇冠（logo_style=1）同步扩到同一画布 40×31，图案不动。 */
  int up = R * 20 / 96 + 3;  /* v14：皇冠 + ROLEX + RELAX 整体上移 3px */
  /* v17：圆盘 logo 组（皇冠+ROLEX+RELAX）整体下移 5px，方屏不动 */
  int logo_dy = is_round ? 5 : 0;
  if (s_crown_bitmap) {
    GSize cs = gbitmap_get_bounds(s_crown_bitmap).size;
    int cw = cs.w;  /* v16/v18：位图实际宽 40（左右对称扩图） */
    int ch = cs.h;  /* v16/v18：位图实际高 31 */
    GRect crown_rect = GRect(center.x - (cw == 39 ? 19 : 20),
                             center.y - R * 40 / 100 - ch - up + 4 + logo_dy,
                             cw, ch);
    graphics_draw_bitmap_in_rect(ctx, s_crown_bitmap, crown_rect);
  }
  /* ROLEX 下移 2px（给下移 4px 的皇冠让出 1px 空隙），RELAX 下移 12px，
   * 两者彻底分开；RELAX 改 Caveat 手写体（与标语同字体），v14 字号 16
   * （比 ROLEX 小一号）。ROLEX / RELAX 颜色跟配色方案。 */
  int rolex_y = center.y - R * 30 / 100 - up + 2 + logo_dy;
  draw_text_centered(ctx, "ROLEX",
#ifdef PBL_ROUND
                     fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD),  /* v1.1 PR2: one size down */
#else
                     fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
#endif
                     center.x, rolex_y, 80, 20, accent);
  /* v1.2: complete logo mimics a real Rolex — no strikethrough,
   * no RELAX underneath. Broken style keeps both (the joke). */
  if (s_settings.logo_style != LOGO_STYLE_COMPLETE) {
    graphics_context_set_stroke_color(ctx, GColorBlack);
    graphics_draw_line(ctx, GPoint(center.x - 26, rolex_y - 1),
                       GPoint(center.x + 26, rolex_y + 3));
    graphics_draw_line(ctx, GPoint(center.x - 24, rolex_y + 3),
                       GPoint(center.x + 24, rolex_y - 2));
    draw_text_centered(ctx, "RELAX", s_relax_font,
                       center.x, center.y - R * 20 / 100 - up + 12 + logo_dy, 70, 20, accent);
  }

  /* 盘面标语，6 点上方（Caveat 手写体），v14 再下移 10px。
   * 居中已核实：v12 截图实测标语包围盒中心 x=100.5，屏幕中心 x=100，
   * 居中（0.5px 为字形取整误差）。标语颜色跟配色方案。
   * v17：标语可隐藏（设置 toggle，默认显示）；文本可自定义
   * （设置输入框，默认 "Life is a fucking movie"，存 persist 101）。
   * BPM 位置不动。 */
  if (s_settings.show_slogan) {
    /* v18：标语含中文字符时改用系统字体画。Caveat 子集是 ASCII
     * （U+0020–007E），没有中文字；固件自带系统字体也是拉丁文，
     * 中文靠中文语言包（把中文字做到系统字体里）。没装语言包的
     * 手表上中文仍显示不出来；模拟器没有语言包，只能验证“含中
     * 文时切换到了系统字体”这个逻辑，中文实际显示要真机验证。
     * 检测：文本里有字节 >= 0x80 即含非 ASCII（中文是多字节 UTF-8）。 */
    GFont slogan_font = slogan_has_non_ascii(s_slogan_text)
        ? fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD)
        : s_slogan_font;
    draw_text_centered(ctx, s_slogan_text, slogan_font,
                       center.x, center.y + R * 30 / 100 + 36, 180, 24, accent);
  }

  /* 3 点位日期窗：白底黑字，2px 黑框（白底表盘上靠黑框区分窗体）。
   * v17：日期窗中心与星期中心关于表盘中轴对称（星期左移 23px 后，
   * 日期窗中心 x = center.x + R*52/100 + 23）。
   * v18：星期和日期各往回挪半个字符宽（5px），偏移 23 → 18。 */
  int dw_w = R * 30 / 100, dw_h = R * 26 / 100;
  int dw_x = center.x + R * 52 / 100 + 18 - dw_w / 2;
  int dw_y = center.y - dw_h / 2;
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_rect(ctx, GRect(dw_x, dw_y, dw_w, dw_h), 2, GCornersAll);
  graphics_context_set_stroke_color(ctx, GColorBlack);
  graphics_draw_rect(ctx, GRect(dw_x, dw_y, dw_w, dw_h));
  graphics_draw_rect(ctx, GRect(dw_x + 1, dw_y + 1, dw_w - 2, dw_h - 2));
  char date_buf[4];
  snprintf(date_buf, sizeof(date_buf), "%d", s_now.tm_mday);
  GFont date_font = fonts_get_system_font(R >= 85 ? FONT_KEY_GOTHIC_18_BOLD
                                                  : FONT_KEY_GOTHIC_14_BOLD);
  /* v17：日期数字在框内上下居中。graphics_draw_text 是顶对齐，数字
   * 墨中心在文本框顶下 12px（GOTHIC_18_BOLD 实测：emery/gabbro
   * v16 截图一致，墨顶 = 框顶+7、墨高 11、墨中心 = 框顶+12）。
   * 原来文本框顶 = 窗口顶，墨中心 = 窗口顶+12；窗口高 24px（方屏）
   * 时正好居中（偏 0.5px），窗口高 32px（圆屏）时数字偏上 3.5px
   * （实测：上沿空 5px、下沿空 12px）。现把文本框顶移到
   * 窗口中心下 12px 处，墨中心落在窗口中心。GOTHIC_14_BOLD
   * （小屏）窗口矮、原来只偏约 1px，沿用原画法。 */
  int date_rect_y = (R >= 85) ? (dw_y + dw_h / 2 - 12) : dw_y;
  draw_text_centered(ctx, date_buf, date_font,
                     dw_x + dw_w / 2, date_rect_y + dw_h / 2, dw_w, dw_h,
                     GColorBlack);

  /* ---- 底部读数：心率（正式版）。v14 去爱心：纯文字 "95 BPM"
   * 一行居中，放在标语正下方、底部框线上方（Time 2 上约 y=205）。心率取手表本地缓存值
   * （health_service_peek_current_value），每分钟刷新一次；
   * 不需要 JS、不需要 AppMessage。无读数时
   * 显示占位 "95 BPM"（模拟器校对位置用；真机几乎总有缓存值）。
   * 没有心率传感器的平台（aplite）不显示。
   * v15：圆屏（chalk、gabbro）没有心率传感器，BPM 隐藏——
   * 否则真机圆屏会永久显示一个假的 95 BPM；只在方屏画。 */
#ifdef PBL_HEALTH
  if (!is_round) {
    int hr = s_data.hr_bpm > 0 ? s_data.hr_bpm : 95;
    char hr_buf[12];
    snprintf(hr_buf, sizeof(hr_buf), "%d BPM", hr);
    draw_text_centered(ctx, hr_buf,
                       fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD),
                       center.x, hr_y, 100, 18, GColorBlack);
  }
#endif

  /* ---- 指针（最后画，压在最上层）---- */
  int32_t hour_angle =
      (int32_t)(((s_now.tm_hour % 12) * 60 + s_now.tm_min) * TRIG_MAX_ANGLE / 720);
  int32_t min_angle =
      (int32_t)((s_now.tm_min * 60 + s_now.tm_sec) * TRIG_MAX_ANGLE / 3600);
  int32_t sec_angle = (int32_t)(s_now.tm_sec * TRIG_MAX_ANGLE / 60);
  /* 时分针：黑色扁平针身 + 细配色嵌条（v14：嵌条半宽 2 → 1，约 2px
   * 宽；针总宽不变，黑边相应加宽），嵌条两头留黑（针尖留黑 8px、
   * 针根从中心起 10px 处才开始）。v17：时针改细，半宽 5 → 4，
   * 与分针一样宽；嵌条不变。 */
  draw_hand(ctx, center, hour_angle, R * 52 / 100, 4, R * 12 / 100,
            GColorBlack, accent, 1, 8, 10);
  draw_hand(ctx, center, min_angle, R * 78 / 100, 4, R * 12 / 100,
            GColorBlack, accent, 1, 8, 10);
  /* 秒针：配色细直杆、末端平齐，带短尾；秒针开关关掉时不画 */
  if (s_settings.show_second) {
    draw_hand(ctx, center, sec_angle, R * 85 / 100, 1, R * 15 / 100,
              accent, accent, 0, 0, 0);
  }
  /* 轴心：白点 + 黑圈（参考图样式） */
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_circle(ctx, center, 5);
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_fill_circle(ctx, center, 3);
}

/* ---------------- 心率（表内缓存值） ---------------- */

/* 直接抄 91 Dub 的 read_health()：手表端本地取数，不需要 JS、
 * 不需要 AppMessage。 */
static void refresh_heart_rate(void) {
#ifdef PBL_HEALTH
  HealthValue v = health_service_peek_current_value(HealthMetricHeartRateBPM);
  s_data.hr_bpm = (int)v;
#else
  s_data.hr_bpm = 0;
#endif
}

/* ---------------- 时间 ---------------- */

static void update_time(void) {
  time_t temp = time(NULL);
  struct tm *tick_time = localtime(&temp);
  int old_min = s_now.tm_min;
  s_now = *tick_time;
  if (s_now.tm_min != old_min) {
    refresh_heart_rate(); /* 每分钟刷新一次心率缓存值 */
  }
  layer_mark_dirty(s_dial_layer);
}

static void tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  update_time();
}

/* 按秒针开关订阅 tick：开 = 每秒刷新（秒针走动），关 = 每分钟
 * 刷新（不画秒针，降低屏幕刷新、省电）。设置变更后重新订阅。 */
static void apply_tick_subscription(void) {
  tick_timer_service_unsubscribe();
  tick_timer_service_subscribe(s_settings.show_second ? SECOND_UNIT
                                                     : MINUTE_UNIT,
                               tick_handler);
}

/* ---------------- AppMessage ---------------- */

/* 接收 Clay 设置：秒针显示开关（toggle，int32）+ 配色方案
 * （select，cstring "0"–"3"，也兼容 int32）+ 皇冠样式
 * （select，cstring "0" 破碎款 / "1" 完整版，也兼容 int32）
 * + 标语开关（toggle，int32，v17）+ 自定义标语文本
 * （input，cstring，v17，单独存 persist key 101）。
 * 注意：SDK 4.x 里 MESSAGE_KEY_* 是 extern uint32_t 变量
 * （不是 #define 常量），不能用在 switch 的 case 标签里，
 * 所以这里用 if/else。
 * 设置变更后：持久化、配色或皇冠样式变了就重载皇冠位图、
 * 重订阅 tick、重绘。
 * 注意：aplite 收件箱只有 124 字节，自定义标语较长时整条设置
 * 消息可能被 aplite 丢弃（其他 6 平台不受影响）。 */
static void inbox_received_handler(DictionaryIterator *iter, void *context) {
  bool settings_changed = false;
  bool crown_changed = false;
  Tuple *t = dict_read_first(iter);
  while (t != NULL) {
    uint32_t key = t->key;
    if (key == MESSAGE_KEY_show_second) {
      int32_t v = (t->type == TUPLE_INT) ? (int32_t)t->value->int32 : 1;
      if (v != s_settings.show_second) {
        s_settings.show_second = v ? 1 : 0;
        settings_changed = true;
      }
    } else if (key == MESSAGE_KEY_show_slogan) {
      int32_t v = (t->type == TUPLE_INT) ? (int32_t)t->value->int32 : 1;
      if (v != s_settings.show_slogan) {
        s_settings.show_slogan = v ? 1 : 0;
        settings_changed = true;
      }
    } else if (key == MESSAGE_KEY_slogan_text) {
      if (t->type == TUPLE_CSTRING) {
        const char *new_text = t->value->cstring;
        /* 输入框清空时回默认标语（想隐藏标语用开关，不用清空） */
        if (new_text == NULL || new_text[0] == '\0') {
          new_text = "Life is a fucking movie";
        }
        if (strncmp(s_slogan_text, new_text, SLOGAN_MAX_LEN) != 0) {
          strncpy(s_slogan_text, new_text, SLOGAN_MAX_LEN - 1);
          s_slogan_text[SLOGAN_MAX_LEN - 1] = '\0';
          persist_write_string(SLOGAN_KEY, s_slogan_text);
          settings_changed = true;
        }
      }
    } else if (key == MESSAGE_KEY_color_scheme) {
      int32_t v = 0;
      if (t->type == TUPLE_CSTRING) {
        v = atoi(t->value->cstring);
      } else if (t->type == TUPLE_INT) {
        v = (int32_t)t->value->int32;
      }
      if (v < COLOR_SCHEME_BLUE || v > COLOR_SCHEME_GREEN) v = COLOR_SCHEME_BLUE;
      if (v != s_settings.color_scheme) {
        s_settings.color_scheme = v;
        crown_changed = true;
        settings_changed = true;
      }
    } else if (key == MESSAGE_KEY_logo_style) {
      int32_t v = 0;
      if (t->type == TUPLE_CSTRING) {
        v = atoi(t->value->cstring);
      } else if (t->type == TUPLE_INT) {
        v = (int32_t)t->value->int32;
      }
      if (v < LOGO_STYLE_BROKEN || v > LOGO_STYLE_COMPLETE) v = LOGO_STYLE_BROKEN;
      if (v != s_settings.logo_style) {
        s_settings.logo_style = v;
        crown_changed = true;
        settings_changed = true;
      }
    }
    t = dict_read_next(iter);
  }
  if (settings_changed) {
    persist_write_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
    if (crown_changed) {
      gbitmap_destroy(s_crown_bitmap);
      s_crown_bitmap = gbitmap_create_with_resource(
          scheme_crown_resource(s_settings.color_scheme, s_settings.logo_style));
    }
    apply_tick_subscription();
    layer_mark_dirty(s_dial_layer);
  }
}

static void inbox_dropped_handler(AppMessageResult reason, void *context) {
  APP_LOG(APP_LOG_LEVEL_WARNING, "AppMessage dropped: %d", (int)reason);
}

/* ---------------- 窗口 ---------------- */

static void main_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  s_dial_layer = layer_create(bounds);
  layer_set_update_proc(s_dial_layer, dial_update_proc);
  layer_add_child(window_layer, s_dial_layer);
}

static void main_window_unload(Window *window) {
  layer_destroy(s_dial_layer);
}

static void init(void) {
  /* 先读持久化设置（无记录时用默认值：蓝配色、显示秒针、
   * 破碎款皇冠、显示标语），再按配色 + 皇冠样式加载皇冠位图。
   * 旧版存的数据较短（v16 存 12 字节）：读进新 struct 时
   * show_slogan 保持初始化时的默认值 1（显示）。 */
  if (persist_exists(SETTINGS_KEY)) {
    persist_read_data(SETTINGS_KEY, &s_settings, sizeof(s_settings));
    if (s_settings.color_scheme < COLOR_SCHEME_BLUE ||
        s_settings.color_scheme > COLOR_SCHEME_GREEN) {
      s_settings.color_scheme = COLOR_SCHEME_BLUE;
    }
    s_settings.show_second = s_settings.show_second ? 1 : 0;
    if (s_settings.logo_style < LOGO_STYLE_BROKEN ||
        s_settings.logo_style > LOGO_STYLE_COMPLETE) {
      s_settings.logo_style = LOGO_STYLE_BROKEN;
    }
    s_settings.show_slogan = s_settings.show_slogan ? 1 : 0;
  }
  /* 自定义标语文本（v17）：单独存 persist key 101，无记录时用默认 */
  if (persist_exists(SLOGAN_KEY)) {
    persist_read_string(SLOGAN_KEY, s_slogan_text, sizeof(s_slogan_text));
    if (s_slogan_text[0] == '\0') {
      strncpy(s_slogan_text, "Life is a fucking movie", SLOGAN_MAX_LEN - 1);
      s_slogan_text[SLOGAN_MAX_LEN - 1] = '\0';
    }
  }
  s_slogan_font =
      fonts_load_custom_font(resource_get_handle(RESOURCE_ID_FONT_SLOGAN_20));
  s_relax_font =
      fonts_load_custom_font(resource_get_handle(
#ifdef PBL_ROUND
      RESOURCE_ID_FONT_RELAX_18));  /* v1.1 PR2: RELAX slightly larger */
#else
      RESOURCE_ID_FONT_RELAX_16));
#endif
  s_crown_bitmap = gbitmap_create_with_resource(
      scheme_crown_resource(s_settings.color_scheme, s_settings.logo_style));

  time_t temp = time(NULL);
  s_now = *localtime(&temp);
  refresh_heart_rate();

  s_main_window = window_create();
  window_set_background_color(s_main_window, GColorBlack);
  window_set_window_handlers(s_main_window, (WindowHandlers){
    .load = main_window_load,
    .unload = main_window_unload,
  });
  window_stack_push(s_main_window, true);

  app_message_register_inbox_received(inbox_received_handler);
  app_message_register_inbox_dropped(inbox_dropped_handler);
  app_message_open(app_message_inbox_size_maximum(),
                   app_message_outbox_size_maximum());

  apply_tick_subscription();
}

static void deinit(void) {
  fonts_unload_custom_font(s_slogan_font);
  fonts_unload_custom_font(s_relax_font);
  gbitmap_destroy(s_crown_bitmap);
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
