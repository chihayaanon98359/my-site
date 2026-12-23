#include <fstream>
#include <iostream>
#include <string>

int main() {
    const std::string html = R"html(<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>神奇妙妙屋 · 浏览资源</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body {
    min-height: 100vh;
    background: linear-gradient(to bottom, #1e0a3c 0%, #3b0764 50%, #581c87 100%);
    background-attachment: fixed;
    color: #e6e8ee;
    font-family: "Microsoft YaHei", system-ui, -apple-system, sans-serif;
  }
  .container { max-width: 1120px; margin: 0 auto; padding: 44px 24px 80px; }
  .topbar { display: flex; align-items: center; justify-content: space-between; margin-bottom: 20px; }
  .topbar h1 { font-size: 22px; font-weight: 700; }
  .hint { font-size: 12px; color: #c4b5fd; }
  .hint kbd {
    display: inline-block; padding: 1px 6px; border-radius: 4px;
    background: rgba(255,255,255,.1); border: 1px solid rgba(255,255,255,.2); color: #f5f3ff; font-size: 11px;
  }
  .search {
    display: flex; align-items: center; gap: 10px;
    background: rgba(15,12,30,.55); border: 1px solid rgba(196,181,253,.25); border-radius: 9px;
    padding: 0 14px; height: 44px; margin-bottom: 16px;
  }
  .search:focus-within { border-color: #c084fc; }
  .search input {
    flex: 1; background: none; border: 0; outline: none;
    color: #f5f3ff; font-size: 14px;
  }
  .search input::placeholder { color: #a78bbd; }
  .search .slash { font-size: 12px; color: #a78bbd; border: 1px solid rgba(196,181,253,.25); border-radius: 4px; padding: 1px 6px; }
  .count { font-size: 12px; color: #c4b5fd; margin-bottom: 18px; }
  .grid {
    display: grid;
    grid-template-columns: repeat(auto-fill, minmax(310px, 1fr));
    gap: 16px;
  }
  .card {
    background: rgba(17,14,34,.82); border: 1px solid rgba(196,181,253,.22); border-radius: 12px;
    padding: 18px; display: flex; flex-direction: column; gap: 12px;
    transition: border-color .15s, transform .15s;
  }
  .card:hover { border-color: rgba(196,181,253,.55); transform: translateY(-2px); }
  .card-head { display: flex; align-items: flex-start; gap: 12px; }
  .thumb {
    width: 62px; height: 44px; border-radius: 6px; flex: none;
    display: flex; align-items: center; justify-content: center;
    color: #fff; font-size: 11px; font-weight: 700; letter-spacing: .5px;
  }
  .subtitle { flex: 1; font-size: 12px; color: #b9a7d6; padding-top: 4px; }
  .fav {
    width: 28px; height: 28px; border-radius: 50%; flex: none;
    background: rgba(255,255,255,.08); border: 1px solid rgba(196,181,253,.25);
    display: flex; align-items: center; justify-content: center;
    color: #a78bbd; cursor: pointer; font-size: 15px; user-select: none;
  }
  .fav.on { color: #f43f5e; border-color: #f43f5e88; }
  .card h2 { font-size: 17px; font-weight: 700; color: #f5f3ff; }
  .card .desc { font-size: 13px; color: #cfc1e8; line-height: 1.65; flex: 1; }
  .tags { display: flex; flex-wrap: wrap; gap: 6px; }
  .tag { font-size: 11px; color: #c4b5fd; background: rgba(124,58,237,.25); padding: 3px 9px; border-radius: 5px; }
  .card-foot {
    display: flex; align-items: center; justify-content: space-between;
    border-top: 1px solid rgba(196,181,253,.18); padding-top: 12px; font-size: 12px; color: #a78bbd;
  }
  .actions { display: flex; gap: 14px; }
  .actions a, .actions button { color: #c4b5fd; text-decoration: none; background: none; border: 0; cursor: pointer; font-size: 12px; padding: 0; }
  .actions a:hover, .actions button:hover { color: #fff; }

  /* 详情弹窗 */
  .mask {
    position: fixed; inset: 0; background: rgba(5,3,15,.72); z-index: 50;
    display: none; align-items: center; justify-content: center; padding: 20px;
  }
  .mask.show { display: flex; }
  .modal {
    width: min(660px, 100%); max-height: 90vh;
    background: #141824; border: 1px solid #2e3550; border-radius: 14px;
    display: flex; flex-direction: column; overflow: hidden;
    box-shadow: 0 30px 80px rgba(0,0,0,.6);
  }
  .modal-head {
    padding: 22px 24px; display: flex; align-items: flex-start; gap: 14px;
    border-bottom: 1px solid #252b3d; position: relative;
  }
  .modal-head .thumb { width: 68px; height: 50px; font-size: 12px; }
  .modal-title { flex: 1; }
  .modal-title .en { font-size: 12px; color: #8b93a6; margin-bottom: 4px; }
  .modal-title h2 { font-size: 20px; font-weight: 700; color: #f5f3ff; margin-bottom: 6px; }
  .modal-title .sub { font-size: 12px; color: #9aa1b2; line-height: 1.6; }
  .close {
    width: 30px; height: 30px; border-radius: 50%; flex: none;
    background: #232a3c; border: 0; color: #9aa1b2; font-size: 18px; cursor: pointer;
  }
  .close:hover { color: #fff; }
  .modal-body { padding: 20px 24px; overflow-y: auto; }
  .meta-line { font-size: 12px; color: #7b8394; margin-bottom: 16px; }
  .modal-body p { font-size: 13px; color: #c2c8d6; line-height: 1.85; margin-bottom: 12px; }
  .info-table { margin-top: 18px; border: 1px solid #252b3d; border-radius: 10px; overflow: hidden; }
  .info-row { display: grid; grid-template-columns: 1fr 1fr; }
  .info-cell { padding: 13px 16px; border-bottom: 1px solid #252b3d; }
  .info-row:last-child .info-cell { border-bottom: 0; }
  .info-cell:nth-child(odd) { border-right: 1px solid #252b3d; }
  .info-cell .k { font-size: 11px; color: #7b8394; margin-bottom: 5px; }
  .info-cell .v { font-size: 14px; font-weight: 600; color: #e6e8ee; }
  .modal-foot {
    padding: 14px 24px; border-top: 1px solid #252b3d;
    display: flex; align-items: center; gap: 10px;
  }
  .btn {
    border: 1px solid #2e3550; background: #1c2233; color: #c2c8d6;
    border-radius: 8px; padding: 9px 15px; font-size: 13px; cursor: pointer;
  }
  .btn:hover { background: #262e44; color: #fff; }
  .btn.on { color: #f43f5e; border-color: #f43f5e88; }
  .btn-primary {
    margin-left: auto; border: 0; background: #bef264; color: #1a2e05;
    font-weight: 700; text-decoration: none;
  }
  .btn-primary:hover { background: #a3e635; color: #1a2e05; }
</style>
</head>
<body>
  <div class="container">
    <div class="topbar">
      <h1>浏览资源</h1>
      <span class="hint">按 <kbd>/</kbd> 快速搜索</span>
    </div>

    <div class="search">
      <span>🔍</span>
      <input id="q" type="text" placeholder="搜索资源、游戏或游戏系列，例如：魔兽争霸、冰封王座">
      <span class="slash">/</span>
    </div>

    <div class="count" id="count">共 6 个资源 · 按名称排序</div>
    <div class="grid" id="grid"></div>
  </div>

  <div class="mask" id="mask">
    <div class="modal" id="modal"></div>
  </div>

<script>
  const R = [
    { tag:'心理恐怖', name:'米塔', en:'MiSide', bg:'linear-gradient(135deg,#be185d,#7c3aed)', short:'MiSide',
      desc:'心理恐怖冒险《米塔》（MiSide）Windows 安装包，单文件约 1.94 GB。',
      tags:['#米塔','#MiSide','#心理恐怖'], updated:'2026.12.21', size:'1.94 GB', version:'1.0', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《米塔》（MiSide）是一款由 AIHASTO 开发的心理恐怖冒险游戏，讲述玩家被虚拟世界的"米塔"吸引，逐步陷入真实与虚拟界限模糊的故事。',
      note:'本站收录的安装包为 Windows 安装程序，单文件约 1.94 GB，通过夸克网盘分享，点击「下载安装包」即可前往下载，下载后解压运行即可安装。' },
    { tag:'即时战略', name:'魔兽争霸Ⅲ：冰封王座', en:'Warcraft III: The Frozen Throne', bg:'linear-gradient(135deg,#1e3a8a,#0f766e)', short:'WAR3',
      desc:'经典即时战略《魔兽争霸Ⅲ》冰封王座 Windows 安装包，单文件约 1.11 GB。',
      tags:['#魔兽争霸','#冰封王座','#即时战略'], updated:'2026.12.17', size:'1.11 GB', version:'1.27a', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《魔兽争霸Ⅲ：冰封王座》（Warcraft III: The Frozen Throne）是暴雪娱乐推出的经典即时战略资料片，包含人族、兽族、亡灵、暗夜精灵四大种族与丰富战役。',
      note:'本站收录的安装包为 Windows 安装程序，单文件约 1.11 GB，通过夸克网盘分享，点击「下载安装包」即可前往下载，下载后运行安装程序即可安装。' },
    { tag:'动作射击', name:'生化危机6', en:'Resident Evil 6', bg:'linear-gradient(135deg,#374151,#991b1b)', short:'RE6',
      desc:'经典动作射击《生化危机6》（Resident Evil 6）Windows 安装包，分卷共约 16.33 GB。',
      tags:['#生化危机','#RE6','#Resident Evil 6'], updated:'2026.12.20', size:'16.33 GB', version:'1.0', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《生化危机6》（Resident Evil 6）是卡普空推出的经典动作射击游戏，包含里昂、克里斯、杰克、艾达多条主线，支持单人战役与多人对战玩法。',
      note:'本站收录的安装包为 Windows 安装程序，由多个分卷文件组成，合计约 16.33 GB，通过夸克网盘分享。请下载后将全部分卷放在同一文件夹内，运行主程序即可安装。' },
    { tag:'第一人称射击', name:'使命召唤5：战争世界', en:'Call of Duty: World at War', bg:'linear-gradient(135deg,#4b5563,#78350f)', short:'COD5',
      desc:'经典第一人称射击《使命召唤5：战争世界》（COD5）Windows 安装包，分卷共约 6.94 GB。',
      tags:['#使命召唤','#战争世界','#COD5'], updated:'2026.12.15', size:'6.94 GB', version:'1.7', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《使命召唤5：战争世界》（Call of Duty: World at War）以第二次世界大战为背景，包含太平洋与东线战场单人战役及经典的僵尸模式。',
      note:'本站收录的安装包为 Windows 安装程序，由多个分卷文件组成，合计约 6.94 GB，通过夸克网盘分享。请下载后将全部分卷放在同一文件夹内，运行主程序即可安装。' },
    { tag:'第一人称射击', name:'使命召唤7：黑色行动', en:'Call of Duty: Black Ops', bg:'linear-gradient(135deg,#1f2937,#065f46)', short:'COD7',
      desc:'经典第一人称射击《使命召唤7：黑色行动》（COD7）Windows 安装包，分卷共约 10.75 GB。',
      tags:['#使命召唤','#黑色行动','#COD7'], updated:'2026.12.16', size:'10.75 GB', version:'1.0', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《使命召唤7：黑色行动》（Call of Duty: Black Ops）以冷战时期为背景，讲述秘密特工的多线任务，含单人战役、多人对战与僵尸模式。',
      note:'本站收录的安装包为 Windows 安装程序，由多个分卷文件组成，合计约 10.75 GB，通过夸克网盘分享。请下载后将全部分卷放在同一文件夹内，运行主程序即可安装。' },
    { tag:'第一人称射击', name:'使命召唤9：黑色行动2', en:'Call of Duty: Black Ops II', bg:'linear-gradient(135deg,#7c2d12,#3f3f46)', short:'COD9',
      desc:'经典第一人称射击《使命召唤9：黑色行动2》（COD9）Windows 安装包，分卷共约 22.10 GB。',
      tags:['#使命召唤','#黑色行动2','#COD9'], updated:'2026.12.22', size:'22.10 GB', version:'1.5', platform:'Windows', license:'商业软件（安装包）', source:'夸克网盘',
      intro:'《使命召唤：黑色行动2》（Call of Duty: Black Ops II，常称 COD9）是 Treyarch 开发、Activision 发行的第一人称射击游戏，以近未来与冷战时期为背景，包含单人战役、僵尸模式与多人对战等玩法，是《使命召唤》系列的经典作品之一。',
      note:'本站收录的安装包为 Windows 安装程序（Setup），由 COD9-1.bin、COD9-2.bin、COD9-3.bin、COD9-4.bin 共 5 个分卷文件组成，合计约 22.10 GB，版本标准 1.5，安装自时间 2026-12-22。安装包通过夸克网盘分享提供，点击「下载安装包」即可前往下载，下载后请将 5 个文件放在同一文件夹内，运行 COD9.exe 即可安装。' }
  ];

  const grid = document.getElementById('grid');
  const mask = document.getElementById('mask');
  const modal = document.getElementById('modal');
  const q = document.getElementById('q');
  const count = document.getElementById('count');

  // 渲染卡片
  R.forEach((r, i) => {
    const el = document.createElement('div');
    el.className = 'card';
    el.dataset.k = (r.name + ' ' + r.en + ' ' + r.tags.join(' ')).toLowerCase();
    el.innerHTML = `
      <div class="card-head">
        <div class="thumb" style="background:${r.bg}">${r.short}</div>
        <div class="subtitle">${r.en}</div>
        <div class="fav" onclick="this.classList.toggle('on')">♡</div>
      </div>
      <h2>${r.name}</h2>
      <p class="desc">${r.desc}</p>
      <div class="tags">${r.tags.map(t => '<span class="tag">'+t+'</span>').join('')}</div>
      <div class="card-foot">
        <span>更新: ${r.updated}</span>
        <div class="actions">
          <a href="https://pan.quark.cn/s/xxxxxx" target="_blank">↓ 下载</a>
          <button onclick="openModal(${i})">查看 ↗</button>
        </div>
      </div>`;
    grid.appendChild(el);
  });

  // 打开详情弹窗
  window.openModal = function(i) {
    const r = R[i];
    modal.innerHTML = `
      <div class="modal-head">
        <div class="thumb" style="background:${r.bg}">${r.short}</div>
        <div class="modal-title">
          <div class="en">${r.en}</div>
          <h2>${r.name}</h2>
          <div class="sub">${r.desc}</div>
        </div>
        <button class="close" onclick="closeModal()">×</button>
      </div>
      <div class="modal-body">
        <div class="meta-line">更新于 ${r.updated} · 来源：${r.source}</div>
        <p>${r.intro}</p>
        <p>${r.note}</p>
        <div class="info-table">
          <div class="info-row"><div class="info-cell"><div class="k">版本</div><div class="v">${r.version}</div></div><div class="info-cell"><div class="k">大小 / 编辑</div><div class="v">${r.size}</div></div></div>
          <div class="info-row"><div class="info-cell"><div class="k">适用平台</div><div class="v">${r.platform}</div></div><div class="info-cell"><div class="k">授权方式</div><div class="v">${r.license}</div></div></div>
          <div class="info-row"><div class="info-cell"><div class="k">最近更新</div><div class="v">${r.updated}</div></div><div class="info-cell"><div class="k">收录来源</div><div class="v">${r.source}</div></div></div>
        </div>
      </div>
      <div class="modal-foot">
        <button class="btn" onclick="copyLink(this)">复制链接</button>
        <button class="btn" onclick="this.classList.toggle('on')">♡ 收藏</button>
        <a class="btn btn-primary" href="https://pan.quark.cn/s/xxxxxx" target="_blank">↓ 下载安装包</a>
      </div>`;
    mask.classList.add('show');
  };
  window.closeModal = function() { mask.classList.remove('show'); };
  mask.addEventListener('click', e => { if (e.target === mask) closeModal(); });
  window.copyLink = function(btn) {
    navigator.clipboard && navigator.clipboard.writeText('https://pan.quark.cn/s/xxxxxx');
    const old = btn.textContent; btn.textContent = '已复制 ✓';
    setTimeout(() => btn.textContent = old, 1500);
  };

  // 搜索
  function filter() {
    const v = q.value.trim().toLowerCase();
    let n = 0;
    [...grid.children].forEach(c => {
      const ok = !v || c.dataset.k.includes(v);
      c.style.display = ok ? '' : 'none';
      if (ok) n++;
    });
    count.textContent = '共 ' + n + ' 个资源 · 按名称排序';
  }
  q.addEventListener('input', filter);
  document.addEventListener('keydown', e => {
    if (e.key === 'Escape') { closeModal(); if (document.activeElement === q) { q.value=''; filter(); q.blur(); } }
    if (e.key === '/' && document.activeElement !== q) { e.preventDefault(); q.focus(); }
  });
</script>
</body>
</html>
)html";

    std::ofstream out("index.html", std::ios::binary);
    if (!out) {
        std::cerr << "创建 index.html 失败\n";
        return 1;
    }
    out << html;
    out.close();
    std::cout << "已生成 index.html，用浏览器打开即可查看。\n";
    return 0;
}
