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
 * v14：冗余的外部数据功能彻底拿掉（设置项、拉取代码全部删除）。
 * JS 只剩 Clay 配置页：秒针显示开关 + 配色方案，页末有保存按钮
 * （config.json 里的 submit 项）。点保存即关 webview，Clay 的
 * webviewclosed 处理器把设置存进 localStorage 并发到手表。
 * ------------------------------------------------------------------ */

var Clay = require('./clay.js');
var clayConfig = require('./config.json');

/* Language selector (v1.2, Jay 2026-12-16): a dedicated EN / 中文
 * segmented button pinned to the top corner of the settings page.
 * The whole page shows ONE language at a time (no more mixed
 * "中文 / English" labels). Default follows the phone language;
 * the choice is remembered in localStorage.
 * config.json labels stay bilingual as the source dictionary
 * ("中文 / English"); this function rewrites text nodes in place.
 * NOTE: Clay serializes this function into the config page, so it
 * must be fully self-contained (no outside references). */
function customClay() {
  var clayConfig = this;
  clayConfig.on(clayConfig.EVENTS.AFTER_BUILD, function() {
    var OPTION_MAP = {
      '蓝色 Blue': ['蓝色', 'Blue'],
      '金色 Gold': ['金色', 'Gold'],
      '红色 Red': ['红色', 'Red'],
      '绿色 Green': ['绿色', 'Green'],
      '破碎款 Broken': ['破碎款', 'Broken'],
      '完整版 Complete': ['完整版', 'Complete']
    };
    function splitLang(text) {
      var t = text.replace(/^\s+|\s+$/g, '');
      if (OPTION_MAP[t]) return OPTION_MAP[t];
      var i = t.indexOf(' / ');
      if (i > 0) return [t.slice(0, i), t.slice(i + 3)];
      i = t.indexOf('。/ ');
      if (i > 0) return [t.slice(0, i + 1), t.slice(i + 3)];
      return null;
    }
    /* collect translatable text nodes + button values once */
    var entries = [];
    var walker = document.createTreeWalker(
        document.body, NodeFilter.SHOW_TEXT, null, false);
    var node;
    while ((node = walker.nextNode())) {
      var pair = splitLang(node.nodeValue);
      if (pair) entries.push({node: node, zh: pair[0], en: pair[1]});
    }
    var buttons = document.querySelectorAll(
        'input[type="submit"], input[type="button"], button');
    for (var b = 0; b < buttons.length; b++) {
      var bp = splitLang(buttons[b].value || buttons[b].textContent || '');
      if (bp) entries.push({el: buttons[b], zh: bp[0], en: bp[1]});
    }
    /* Segmented EN | 中文 control, in-flow at the top right (v1.2.1).
     * Clay's generic button style sets min-width:12rem, margin and
     * padding, which stretched each half to 12rem and overflowed the
     * page (foldable + regular phones). Every property Clay sets is
     * overridden inline here; the bar sizes to its content, never
     * wider than the page, and sits in normal flow above the heading
     * so it cannot overlap the title or the first setting. */
    var wrap = document.createElement('div');
    wrap.setAttribute('style',
        'display:flex;justify-content:flex-end;box-sizing:border-box;' +
        'width:100%;max-width:100%;padding:10px 0 8px;margin:0');
    var bar = document.createElement('div');
    bar.setAttribute('style',
        'display:flex;flex:0 1 auto;box-sizing:border-box;' +
        'width:auto;max-width:100%;margin:0;padding:0;' +
        'border:1px solid #888;border-radius:16px;' +
        'overflow:hidden;font-size:14px;line-height:1;background:#fff');
    function makeBtn(label, lang) {
      var btn = document.createElement('button');
      btn.type = 'button';
      btn.textContent = label;
      btn.setAttribute('style',
          'flex:0 0 auto;box-sizing:border-box;width:auto;min-width:0;' +
          'max-width:none;margin:0;border:0;border-radius:0;' +
          'padding:6px 14px;background:transparent;cursor:pointer;' +
          'font-size:14px;line-height:1.2;font-weight:400;' +
          'letter-spacing:normal;text-transform:none;text-align:center;' +
          '-webkit-tap-highlight-color:transparent');
      btn.onclick = function() { apply(lang); };
      bar.appendChild(btn);
      return btn;
    }
    var btnEn = makeBtn('EN', 'en');
    var btnZh = makeBtn('中文', 'zh');
    wrap.appendChild(bar);
    var form = document.getElementById('main-form');
    if (form && form.firstChild) form.insertBefore(wrap, form.firstChild);
    else if (form) form.appendChild(wrap);
    else document.body.insertBefore(wrap, document.body.firstChild);
    function apply(lang) {
      for (var i = 0; i < entries.length; i++) {
        var e = entries[i];
        var text = (lang === 'zh') ? e.zh : e.en;
        if (e.node) e.node.nodeValue = text;
        else if (e.el.value !== undefined && e.el.tagName === 'INPUT') {
          e.el.value = text;
        } else e.el.textContent = text;
      }
      btnEn.style.background = (lang === 'en') ? '#007aff' : 'transparent';
      btnEn.style.color = (lang === 'en') ? '#fff' : '#000';
      btnZh.style.background = (lang === 'zh') ? '#007aff' : 'transparent';
      btnZh.style.color = (lang === 'zh') ? '#fff' : '#000';
      try { localStorage.setItem('relax-lang', lang); } catch (err) {}
    }
    var saved = null;
    try { saved = localStorage.getItem('relax-lang'); } catch (err) {}
    var initial = saved ||
        ((navigator.language || '').toLowerCase().indexOf('zh') === 0
            ? 'zh' : 'en');
    apply(initial);
  });
}

var clay = new Clay(clayConfig, customClay);
