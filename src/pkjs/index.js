/* ------------------------------------------------------------------
 * Relax 表盘 — 手机端 JS（PebbleKit JS，跑在 Pebble 手机 App 里）
 *
 * 配置页用 pebble-clay 1.0.4（`./clay.js`，从 npm 包内联进来的
 * 构建产物，MIT 协议）。没有用 npm 依赖的原因：Clay 1.0.4 的
 * package.json 只声明支持 aplite/basalt/chalk/diorite/emery，
 * 缺 flint（Duo 2）和 gabbro（Round 2），构建会在全平台检查处
 * 失败；而且 `pebble build` 会反复改写 node_modules 里打的补丁，
 * 补丁留不住。内联后没有 C 库依赖，构建不再检查平台。
 *
 * v14：Nightscout / 血糖彻底拿掉（设置项、拉取代码全部删除）。
 * JS 只剩 Clay 配置页：秒针显示开关 + 配色方案，页末有保存按钮
 * （config.json 里的 submit 项）。点保存即关 webview，Clay 的
 * webviewclosed 处理器把设置存进 localStorage 并发到手表。
 * ------------------------------------------------------------------ */

var Clay = require('./clay.js');
var clayConfig = require('./config.json');
var clay = new Clay(clayConfig);
