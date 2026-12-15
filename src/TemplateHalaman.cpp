#include "../include/TemplateHalaman.hpp"

std::string TemplateHalaman::html() {
    std::string h;
    h.reserve(31694);
    h += R"HTML(<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Simulasi AMR - Visualisasi PBO</title>
<style>
:root{--bg:#12080a;--panel:#1d1013;--panel2:#2a171b;--garis:#43242a;--teks:#f4e9e8;--redup:#a88d90;--aksen:#b3212a;--aksen2:#d6383f;--kuning:#f0b429;--mawar:#f2a399;--merah:#ff6b5e;--hijau:#43d98a;--biru:#6db3ff;--ungu:#c39bff;--baja:#8e9bb0}
*{box-sizing:border-box}
body{margin:0;background:radial-gradient(1200px 520px at 20% -10%,#3b1118 0,var(--bg) 62%);color:var(--teks);font:14px/1.5 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;min-height:100vh}
header{max-width:1200px;margin:0 auto;padding:22px 24px 0}
.judul{display:flex;align-items:center;gap:14px}
.logo{width:46px;height:46px;border-radius:12px;background:linear-gradient(135deg,var(--aksen2),#7a141b);display:grid;place-items:center;color:#fff;font-weight:800;font-size:15px;letter-spacing:.5px;box-shadow:0 6px 22px rgba(179,33,42,.45)}
h1{font-size:21px;margin:0;letter-spacing:.2px}
.sub{color:var(--redup);font-size:13px}
.tabs{display:flex;gap:8px;margin:18px 0 0;flex-wrap:wrap}
.tab{background:var(--panel);border:1px solid var(--garis);color:var(--redup);padding:9px 16px;border-radius:999px;cursor:pointer;font:600 13px system-ui,sans-serif;transition:all .2s}
.tab:hover{color:var(--teks);border-color:#6a3a42}
.tab.on{background:var(--aksen);border-color:var(--aksen2);color:#fff}
.tab.ed{border-style:dashed}
.wrap{max-width:1200px;margin:16px auto 40px;padding:0 24px;display:grid;grid-template-columns:minmax(0,1.4fr) minmax(300px,1fr);gap:18px;align-items:start}
@media(max-width:900px){.wrap{grid-template-columns:1fr}}
.kartu{background:var(--panel);border:1px solid var(--garis);border-radius:16px;padding:16px;margin-bottom:16px}
.kartu:last-child{margin-bottom:0}
.kartu h3{margin:0 0 12px;font-size:11px;letter-spacing:.14em;text-transform:uppercase;color:var(--redup);font-weight:700}
.atas{display:flex;align-items:center;justify-content:space-between;gap:10px;flex-wrap:wrap}
.atas h2{margin:0;font-size:17px}
.desk{color:var(--redup);margin:4px 0 14px;font-size:13px}
.chip{display:inline-block;padding:3px 10px;border-radius:999px;font:700 11px system-ui,sans-serif;letter-spacing:.06em;background:var(--panel2);border:1px solid var(--garis);color:var(--redup)}
.chip.aktif{background:rgba(242,163,153,.14);border-color:var(--mawar);color:var(--mawar)}
.chip.hijau{background:rgba(67,217,138,.14);border-color:var(--hijau);color:var(--hijau)}
.chip.kuning{background:rgba(245,184,0,.14);border-color:var(--kuning);color:var(--kuning)}
.chip.merah{background:rgba(255,107,94,.14);border-color:var(--merah);color:var(--merah)}
.lantai{padding:9px;border-radius:14px;background:repeating-linear-gradient(45deg,var(--aksen) 0 12px,#12080a 12px 24px);max-width:700px;margin:0 auto}
.papan{position:relative;width:100%;background:#0d0607;border-radius:7px;overflow:hidden}
.grid{position:absolute;inset:0;display:grid}
.sel{position:relative;border:1px solid rgba(255,255,255,.045);display:grid;place-items:center;transition:background .25s}
.ko{position:absolute;left:3px;top:1px;font-size:9px;color:#384a5e;pointer-events:none}
.sel.jejak{background:rgba(242,163,153,.13)}
.sel.jejak::after{content:"";width:22%;height:22%;border-radius:50%;background:rgba(242,163,153,.6)}
.papan.lihat .sel.asli:not(.tahu){background:repeating-linear-gradient(135deg,rgba(181,140,255,.22) 0 5px,transparent 5px 10px)}
.sel.tahu{background:linear-gradient(145deg,#9aa6ba,#4c586c);box-shadow:inset 0 0 0 2px rgba(0,0,0,.3),0 0 12px rgba(142,155,176,.35);z-index:1}
.sel.tahu::after{display:none}
.sel.baru{animation:pop .55s ease-out}
@keyframes pop{0%{transform:scale(.3);opacity:0}60%{transform:scale(1.18)}100%{transform:scale(1);opacity:1}}
.sel.tujuan{background:rgba(240,180,41,.16);box-shadow:inset 0 0 0 2px var(--kuning)}
.sel.tujuan::after{content:"⚑";width:auto;height:auto;border-radius:0;background:none;color:var(--kuning);font-size:clamp(14px,3.4vw,30px);animation:kib 1.6s ease-in-out infinite}
@keyframes kib{50%{transform:translateY(-3px)}}
.robot{position:absolute;display:grid;place-items:center;transition:left .38s ease,top .38s ease,opacity .4s,filter .4s;z-index:3;pointer-events:none}
.robot svg{width:84%;height:84%;transition:transform .32s ease;filter:drop-shadow(0 3px 6px rgba(0,0,0,.55))}
.robot .cincin{position:absolute;inset:-30%;border-radius:50%;border:2px solid var(--aksen2);opacity:0}
.robot.pindai .cincin{animation:cincin .7s ease-out}
@keyframes cincin{0%{transform:scale(.4);opacity:.9}100%{transform:scale(1.5);opacity:0}}
.robot.padam{filter:grayscale(1) brightness(.7)}
.robot.hilang{opacity:.28;filter:grayscale(1)}
.legenda{display:flex;flex-wrap:wrap;gap:6px 16px;margin:14px 2px 0;color:var(--redup);font-size:12px}
.legenda i{display:inline-block;width:12px;height:12px;border-radius:3px;margin-right:6px;vertical-align:-2px}
.kontrol{display:flex;align-items:center;gap:8px;flex-wrap:wrap;margin-top:16px}
button.k{background:var(--panel2);border:1px solid var(--garis);color:var(--teks);border-radius:10px;padding:8px 13px;cursor:pointer;font:600 13px system-ui,sans-serif;transition:all .15s}
button.k:hover{border-color:var(--aksen2);color:var(--mawar)}
button.utama{background:var(--aksen);border-color:var(--aksen2);color:#fff;min-width:96px}
button.utama:hover{background:var(--aksen2);color:#fff}
#slider{flex:1 1 180px;accent-color:var(--aksen2);min-width:140px}
.k2{display:flex;gap:14px;align-items:center;flex-wrap:wrap;margin-top:12px;color:var(--redup);font-size:12px}
select{background:var(--panel2);color:var(--teks);border:1px solid var(--garis);border-radius:8px;padding:5px 8px}
.posisi{color:var(--redup);font-size:13px;margin-top:10px}
.posisi b{color:var(--teks)}
.batre{position:relative;height:26px;border-radius:8px;background:#0d0607;border:1px solid var(--garis);overflow:hidden}
.isi{height:100%;width:100%;background:var(--hijau);transition:width .4s ease,background .4s}
.batre i{position:absolute;top:0;bottom:0;width:2px}
.m20{left:20%;background:var(--kuning)}
.m10{left:10%;background:var(--merah)}
.barisBat{display:flex;align-items:center;justify-content:space-between;margin-top:10px}
#persen{font-size:28px;font-weight:800;font-variant-numeric:tabular-nums}
.cat{color:var(--redup);font-size:11px;margin-top:6px}
.ubin{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.ub{background:var(--panel2);border-radius:12px;padding:10px 6px;text-align:center}
.ub b{display:block;font-size:22px;font-variant-numeric:tabular-nums}
.ub span{font-size:10px;color:var(--redup);letter-spacing:.05em;text-transform:uppercase}
.grup{margin-bottom:12px}
.grup:last-child{margin-bottom:0}
.grup b{font-size:13px}
.grup small{color:var(--redup);margin-left:6px}
.chips{display:flex;flex-wrap:wrap;gap:6px;margin-top:7px;min-height:26px}
.chips .chip.ok{background:rgba(67,217,138,.12);border-color:rgba(67,217,138,.5);color:var(--hijau)}
.chips .chip.mati{background:rgba(255,107,94,.1);border-color:rgba(255,107,94,.45);color:var(--merah);text-decoration:line-through}
.chips .chip.biru{background:rgba(109,179,255,.12);border-color:rgba(109,179,255,.5);color:var(--biru)}
#log{list-style:none;margin:0;padding:0;max-height:300px;overflow:auto;position:relative;border-radius:10px}
#log li{display:flex;gap:9px;padding:6px 8px;border-radius:8px;cursor:pointer;opacity:.35;transition:opacity .2s,background .2s;font-size:13px}
#log li.lalu{opacity:.8}
#log li.now{opacity:1;background:var(--panel2);box-shadow:inset 3px 0 0 var(--aksen2)}
#log .ik{width:18px;flex:none;text-align:center;color:var(--redup)}
.t-temuan .ik,.t-low .ik{color:var(--kuning)!important}
.t-cutoff .ik,.t-gagal .ik{color:var(--merah)!important}
.t-tiba .ik{color:var(--hijau)!important}
.t-tolak .ik{color:var(--ungu)!important}
.t-mulai .ik,.t-konfig .ik{color:var(--biru)!important}
.t-maju .tx,.t-putar .tx{color:var(--redup)}
.ke,#ed,#bEdit,#bSalin{display:none}
body.edit .ke{display:block}
body.edit #ed{display:block}
body.edit .kp,body.edit .legenda.main{display:none}
body.ebaca #bEdit{display:inline-block}
body.psk #bSalin{display:inline-block}
body.edit .grid{touch-action:none;cursor:crosshair}
#kCtl .kontrol{margin-top:0}
#ed .alat{margin-bottom:0}
#ed .ked{margin-top:14px}
.lantai{position:relative}
@media(min-width:901px){.lantai{max-width:min(700px,max(380px,calc(100vh - 360px)))}}
@media(min-width:901px){.wrap>section{position:sticky;top:14px}#kCtl,#ed{position:sticky;top:14px;z-index:6;box-shadow:0 8px 18px rgba(0,0,0,.45)}}
.alat{display:flex;gap:6px;flex-wrap:wrap}
.alat button{background:var(--panel2);border:1px solid var(--garis);color:var(--teks);border-radius:10px;padding:7px 12px;cursor:pointer;font:600 13px system-ui,sans-serif}
.alat button.on{background:var(--aksen);border-color:var(--aksen2);color:#fff}
.alat button:hover{border-color:var(--aksen2)}
.opsi{display:flex;gap:14px;flex-wrap:wrap;align-items:center;margin-top:12px;color:var(--redup);font-size:12px}
.opsi input[type=number]{width:70px;background:var(--panel2);color:var(--teks);border:1px solid var(--garis);border-radius:8px;padding:5px 8px}
.ringkas{margin-top:10px;color:var(--redup);font-size:13px}
.ringkas b{color:var(--teks)}
.ke ol{margin:0;padding-left:18px;color:var(--redup);font-size:13px}
.ke li{margin-bottom:6px}
.ke li b{color:var(--teks)}
footer{max-width:1200px;margin:0 auto;padding:0 24px 30px;color:var(--redup);font-size:12px}
</style>
</head>
<body>
<header>
  <div class="judul">
    <div class="logo">AMR</div>
    <div>
      <h1>Simulasi Robot Beroda Otonom</h1>
      <div class="sub">Proyek Akhir PBO &middot; keluaran langsung dari program C++ (VisualisasiPeta)</div>
    </div>
  </div>
  <div class="tabs" id="tabs"></div>
</header>
<div class="wrap">
  <section>
    <div class="kartu">
      <div class="atas"><h2 id="judulSk"></h2><span class="chip aktif" id="status">AKTIF</span></div>
      <div class="desk" id="desk"></div>
      <div class="lantai"><div class="papan lihat" id="papan">
        <div class="grid" id="grid"></div>
        <div class="robot" id="robot"><span class="cincin"></span>
          <svg viewBox="0 0 40 40"><rect x="7" y="9" width="26" height="25" rx="7" fill="#f3e4de"/><rect x="7" y="9" width="26" height="25" rx="7" fill="none" stroke="#12080a" stroke-width="1.5" opacity=".4"/><polygon points="20,1.5 29,13 11,13" fill="#d6383f"/><circle cx="20" cy="23" r="4.2" fill="#7a141b"/><circle cx="20" cy="23" r="1.6" fill="#f3e4de"/></svg>
        </div>
      </div></div>
      <div class="posisi" id="posisi"></div>
      <div class="legenda main">
        <span><i style="background:#f3e4de"></i>robot</span>
        <span><i style="background:var(--kuning)"></i>tujuan</span>
        <span><i style="background:#8e9bb0"></i>rintangan diketahui</span>
        <span><i style="background:repeating-linear-gradient(135deg,#b58cff 0 3px,transparent 3px 6px)"></i>belum diketahui</span>
        <span><i style="background:rgba(242,163,153,.6)"></i>jejak</span>
      </div>
    </div>
  </section>
  <aside>
    <div class="kartu" id="ed">
        <h3>Editor rintangan</h3>
        <div class="alat" id="alat">
          <button data-a="ubah" class="on">&#9998; Ubah (klik)</button>
          <button data-a="tambah">&#10010; Tambah</button>
          <button data-a="hapus">&#10006; Hapus</button>
          <button data-a="tujuan">&#9873; Tujuan</button>
          <button data-a="mulai">&#9679; Posisi awal</button>
        </div>
        <div class="opsi">
          <label>Ukuran <select id="eUk"><option value="6">6 x 6</option><option value="8">8 x 8</option><option value="10" selected>10 x 10</option><option value="12">12 x 12</option><option value="14">14 x 14</option><option value="16">16 x 16</option></select></label>
)HTML";
    h += R"HTML(          <label>Sensor <select id="eSen"><option value="keduanya">Ultrasonik + LiDAR</option><option value="ultrasonik">Ultrasonik saja</option><option value="lidar">LiDAR saja</option></select></label>
          <label>Baterai <input type="number" id="eBat" min="10" max="500" value="100"> unit</label>
        </div>
        <div class="kontrol ked">
          <button class="k utama" id="eJalan">&#9654; Jalankan simulasi</button>
          <button class="k" id="eAcak">&#127922; Acak</button>
          <button class="k" id="eBersih">&#128465; Bersihkan</button>
          <button class="k" id="eContoh">Contoh tembok</button>
        </div>
        <div class="ringkas" id="eInfo"></div>
      </div>
    <div class="kartu kp" id="kCtl">
      <h3>Kontrol simulasi</h3>
      <div class="kontrol">
        <button class="k" id="bAwal" title="Ke awal">&#9198;</button>
        <button class="k" id="bPrev" title="Mundur satu langkah">&#9664;</button>
        <button class="k utama" id="bPlay">&#9654; Putar</button>
        <button class="k" id="bNext" title="Maju satu langkah">&#9654;</button>
        <button class="k" id="bAkhir" title="Ke akhir">&#9197;</button>
        <input type="range" id="slider" min="0" max="0" value="0">
      </div>
      <div class="k2">
        <label>Kecepatan <select id="kec"><option value="0.5">0.5x</option><option value="1" selected>1x</option><option value="2">2x</option><option value="4">4x</option></select></label>
        <label><input type="checkbox" id="lihat" checked> Tampilkan rintangan yang belum diketahui robot</label>
        <span id="hitung"></span>
        <button class="k" id="bEdit">&#9998; Kembali mengedit rintangan</button>
        <button class="k" id="bSalin">&#9998; Edit rintangan skenario ini di Editor</button>
      </div>
    </div>
    <div class="kartu ke">
      <h3>Cara memakai editor</h3>
      <ol>
        <li>Pilih alat, lalu <b>klik atau seret</b> di peta untuk menambah/menghapus rintangan.</li>
        <li>Alat <b>Tujuan</b> dan <b>Posisi awal</b> memindahkan bendera dan robot.</li>
        <li>Tekan <b>Jalankan simulasi</b>: robot tidak tahu rintangan, sensor menemukannya satu per satu lalu jalur dihitung ulang (BFS).</li>
        <li>Hasilnya bisa diputar, dijeda, dan dilompati lewat log seperti skenario lain.</li>
      </ol>
    </div>
    <div class="kartu kp">
      <h3>Baterai (ModulBaterai)</h3>
      <div class="batre"><div class="isi" id="isiBat"></div><i class="m20"></i><i class="m10"></i></div>
      <div class="barisBat"><span id="persen">100%</span><span class="chip hijau" id="statusBat">NORMAL</span></div>
      <div class="cat">Garis kuning = low battery 20% &middot; garis merah = cut-off 10%</div>
    </div>
    <div class="kartu kp">
      <h3>Statistik misi</h3>
      <div class="ubin">
        <div class="ub"><b id="sLangkah">0</b><span>langkah</span></div>
        <div class="ub"><b id="sPutar">0</b><span>putaran</span></div>
        <div class="ub"><b id="sTemu">0</b><span>rintangan</span></div>
        <div class="ub"><b id="sReplan">0</b><span>replan</span></div>
      </div>
    </div>
    <div class="kartu kp">
      <h3>Hubungan objek &amp; siklus hidup</h3>
      <div class="grup"><b>Komposisi</b><small>lahir &amp; mati bersama robot</small><div class="chips" id="kom"></div></div>
      <div class="grup"><b>Agregasi</b><small>dibuat di luar, hidup mandiri</small><div class="chips" id="agr"></div><div class="cat" id="catAgr"></div></div>
    </div>
    <div class="kartu kp">
      <h3>Log peristiwa (klik untuk melompat)</h3>
      <ul id="log"></ul>
    </div>
  </aside>
</div>
<footer>Tab skenario dibuat otomatis oleh kelas VisualisasiPeta dari hasil simulasi program C++. Tab Editor Interaktif menjalankan logika yang sama (BFS, sensor, baterai) langsung di browser.</footer>
<script>
(function(){
var DATA=/*DATA*/;
var $=function(s){return document.querySelector(s);};
var IKON={mulai:'&#9654;',putar:'&#8635;',maju:'&#8594;',temuan:'&#9888;',tolak:'&#10005;',low:'&#9889;',cutoff:'&#9940;',tiba:'&#9873;',tutup:'&#9851;',konfig:'&#9881;',gagal:'&#10060;'};
var ARAH=['Utara','Timur','Selatan','Barat'];
var sk=0,i=0,timer=null,ang=0,lastD=null,cells=[],speed=1;
var E={w:10,h:10,obs:{},start:[0,0],goal:[9,9],alat:'ubah'},EDITOR=-1;

function esc(t){return String(t).replace(/&/g,'&amp;').replace(/</g,'&lt;').replace(/>/g,'&gt;');}
function key(a){return a[0]+','+a[1];}

function tabs(){
  var h='';
  DATA.forEach(function(s,n){h+='<button class="tab'+(s.editor?' ed':'')+(n===sk?' on':'')+'" data-n="'+n+'">'+esc(s.judul)+'</button>';});
  $('#tabs').innerHTML=h;
  var b=document.querySelectorAll('.tab');
  for(var k=0;k<b.length;k++){b[k].onclick=function(){load(parseInt(this.getAttribute('data-n'),10));};}
}

function load(n){
  stop();sk=n;i=0;ang=0;lastD=null;
  var S=DATA[n];
  if(S.editor&&S.mode==='edit')bukaEdit();
  document.body.classList.toggle('edit',!!(S.editor&&S.mode==='edit'));
  document.body.classList.toggle('ebaca',!!(S.editor&&S.mode!=='edit'));
  document.body.classList.toggle('psk',!S.editor);
  $('#judulSk').textContent=S.judul;
  $('#desk').textContent=S.deskripsi;
  var g=$('#grid');
  g.style.gridTemplateColumns='repeat('+S.w+',1fr)';
  g.style.gridTemplateRows='repeat('+S.h+',1fr)';
  $('#papan').style.aspectRatio=S.w+' / '+S.h;
  var rb=$('#robot');rb.style.width=(100/S.w)+'%';rb.style.height=(100/S.h)+'%';
  var h='',x,y,r;
  for(r=0;r<S.h;r++){y=S.h-1-r;for(x=0;x<S.w;x++){var t=(x===0&&y===0)?'0,0':(x===0?y:(y===0?x:''));h+='<div class="sel" data-x="'+x+'" data-y="'+y+'"><span class="ko">'+t+'</span></div>';}}
  g.innerHTML=h;
  var nodes=g.children;cells=[];
  for(y=0;y<S.h;y++){for(x=0;x<S.w;x++){cells[y*S.w+x]=nodes[(S.h-1-y)*S.w+x];}}
  var l='';
  S.frames.forEach(function(f,k){l+='<li class="t-'+f.t+'" data-k="'+k+'"><span class="ik">'+(IKON[f.t]||'')+'</span><span class="tx">'+esc(f.m)+'</span></li>';});
  $('#log').innerHTML=l;
  $('#slider').max=Math.max(0,S.frames.length-1);
  tabs();
  tampil(0,true);
}

function chips(daftar,kelas){
  if(!daftar.length)return '<span class="cat">(kosong)</span>';
  return daftar.map(function(n){return '<span class="chip '+kelas+'">'+esc(n)+'</span>';}).join('');
}

function tampil(idx,instan){
  var S=DATA[sk],F=S.frames[idx],P=idx>0?S.frames[idx-1]:null,w=S.w,h=S.h,k;
  i=idx;
  var jej={},langkah=0,putar=0,temu=0,replan=0,padam=false;
  for(k=0;k<=idx;k++){
    var f=S.frames[k];
    jej[f.x+','+f.y]=1;
    if(f.t==='maju')langkah++;
    if(f.t==='putar')putar++;
    if(f.t==='temuan'){replan++;temu+=f.n;}
    if(f.t==='cutoff')padam=true;
  }
  var ks={},pk={},as={};
  F.k.forEach(function(c){ks[key(c)]=1;});
  if(P)P.k.forEach(function(c){pk[key(c)]=1;});
  F.a.forEach(function(c){as[key(c)]=1;});
  var x,y;
  for(y=0;y<h;y++){for(x=0;x<w;x++){
    var kk=x+','+y,cls='sel';
    if(as[kk])cls+=' asli';
    if(jej[kk])cls+=' jejak';
    if(ks[kk]){cls+=' tahu';if(!pk[kk]&&idx>0&&!instan)cls+=' baru';}
    if(F.g[0]===x&&F.g[1]===y)cls+=' tujuan';
    cells[y*w+x].className=cls;
  }}
  var rb=$('#robot');
  rb.style.left=(F.x/w*100)+'%';
  rb.style.top=((h-1-F.y)/h*100)+'%';
  if(lastD===null){ang=F.d*90;}
  else if(F.d!==lastD){var dd=(F.d-lastD+4)%4;ang+=(dd===3?-90:dd*90);}
  lastD=F.d;
  rb.querySelector('svg').style.transform='rotate('+ang+'deg)';
  rb.classList.toggle('padam',padam&&F.t!=='tutup');
  rb.classList.toggle('hilang',F.t==='tutup');
  if(F.t==='temuan'&&!instan){rb.classList.remove('pindai');void rb.offsetWidth;rb.classList.add('pindai');}
  // status
  var st=$('#status'),lab='AKTIF',kl='chip aktif';
  if(F.t==='tutup'){lab='DIHANCURKAN';kl='chip';}
  else if(padam){lab='MATI (CUT-OFF)';kl='chip merah';}
  else if(F.t==='edit'){lab='MODE EDIT';kl='chip kuning';}
  else if(F.t==='tiba'){lab='TIBA DI TUJUAN';kl='chip hijau';}
  else if(F.t==='temuan'){lab='MEMINDAI';kl='chip kuning';}
  st.textContent=lab;st.className=kl;
  $('#posisi').innerHTML='Posisi <b>('+F.x+', '+F.y+')</b> &middot; menghadap <b>'+ARAH[F.d]+'</b> &middot; tujuan <b>('+F.g[0]+', '+F.g[1]+')</b>';
  // baterai
  var b=F.b,ib=$('#isiBat'),sb=$('#statusBat');
  ib.style.width=b+'%';
  var warna='var(--hijau)',sl='NORMAL',sc='chip hijau';
  if(b<=10){warna='var(--merah)';sl='CUT-OFF';sc='chip merah';}
  else if(b<=20){warna='var(--kuning)';sl='LOW BATTERY';sc='chip kuning';}
  ib.style.background=warna;sb.textContent=sl;sb.className=sc;
  $('#persen').textContent=b.toFixed(1)+'%';
  // statistik
  $('#sLangkah').textContent=langkah;$('#sPutar').textContent=putar;$('#sTemu').textContent=temu;$('#sReplan').textContent=replan;
  // hubungan objek
  var hid=F.c===1;
  $('#kom').innerHTML='<span class="chip '+(hid?'ok':'mati')+'">SasisRobot</span><span class="chip '+(hid?'ok':'mati')+'">ModulBaterai</span>';
  $('#agr').innerHTML=chips(F.s,'ok')+chips(F.ac,'biru').replace('(kosong)','');
  $('#catAgr').textContent=hid?'':'Robot sudah dihancurkan, tetapi sensor & aktuator masih hidup (hanya dilepas).';
  // log
  var li=$('#log').children;
  for(k=0;k<li.length;k++){li[k].className='t-'+S.frames[k].t+' '+(k===idx?'now':(k<idx?'lalu':''));}
  var cur=li[idx],lg=$('#log');
  if(cur){lg.scrollTop=cur.offsetTop-lg.clientHeight/2+cur.offsetHeight/2;}
  $('#slider').value=idx;
  $('#hitung').textContent='Frame '+(idx+1)+' / '+S.frames.length;
}

/* ================= EDITOR INTERAKTIF (porting logika C++ ke JavaScript) ================= */
function bangunEditor(){
  EDITOR=DATA.length;
  DATA.push({judul:'✎ Editor Interaktif',deskripsi:'Tambah atau hapus rintangan secara manual, atur tujuan dan posisi awal, lalu jalankan robot langsung di browser.',w:E.w,h:E.h,frames:[],editor:true,mode:'edit'});
  var b=document.querySelectorAll('#alat button'),k;
  for(k=0;k<b.length;k++){b[k].onclick=function(){E.alat=this.getAttribute('data-a');alatTampil();};}
  $('#eUk').onchange=function(){gantiUkuran(parseInt(this.value,10));};
  $('#eBersih').onclick=function(){E.obs={};segarkan();};
  $('#eAcak').onclick=acak;
  $('#eContoh').onclick=contoh;
  $('#eJalan').onclick=jalankanEditor;
  var g=$('#grid'),melukis=false,mode='tambah';
  function sel(ev){var t=document.elementFromPoint(ev.clientX,ev.clientY);while(t&&t!==g&&!(t.getAttribute&&t.getAttribute('data-x')!==null))t=t.parentNode;return(t&&t!==g)?[parseInt(t.getAttribute('data-x'),10),parseInt(t.getAttribute('data-y'),10)]:null;}
  g.addEventListener('pointerdown',function(ev){
    if(!enak())return;var c=sel(ev);if(!c)return;ev.preventDefault();
    var a=E.alat;
    if(a==='tujuan'){setTujuan(c);return;}
    if(a==='mulai'){setMulai(c);return;}
    mode=a==='ubah'?(E.obs[c[0]+','+c[1]]?'hapus':'tambah'):a;
    melukis=true;lukis(c,mode);
  });
  g.addEventListener('pointermove',function(ev){if(!melukis||!enak())return;var c=sel(ev);if(c)lukis(c,mode);});
  window.addEventListener('pointerup',function(){melukis=false;});
  alatTampil();
}
function enak(){var S=DATA[sk];return S&&S.editor&&S.mode==='edit';}
function alatTampil(){var b=document.querySelectorAll('#alat button'),k;for(k=0;k<b.length;k++)b[k].className=b[k].getAttribute('data-a')===E.alat?'on':'';}
function lukis(c,mode){
  var kk=c[0]+','+c[1];
  if(c[0]===E.start[0]&&c[1]===E.start[1])return;
  if(c[0]===E.goal[0]&&c[1]===E.goal[1])return;
  if(mode==='tambah')E.obs[kk]=1;else delete E.obs[kk];
  segarkan();
}
function setTujuan(c){delete E.obs[c[0]+','+c[1]];if(c[0]===E.start[0]&&c[1]===E.start[1])return;E.goal=[c[0],c[1]];segarkan();}
function setMulai(c){delete E.obs[c[0]+','+c[1]];if(c[0]===E.goal[0]&&c[1]===E.goal[1])return;E.start=[c[0],c[1]];segarkan();}
function gantiUkuran(n){
  E.w=n;E.h=n;var o={},k;
  for(k in E.obs){var p=k.split(',');if(+p[0]<n&&+p[1]<n)o[k]=1;}
  E.obs=o;
  if(E.start[0]>=n||E.start[1]>=n)E.start=[0,0];
  if(E.goal[0]>=n||E.goal[1]>=n)E.goal=[n-1,n-1];
  if(E.start[0]===E.goal[0]&&E.start[1]===E.goal[1])E.goal=[n-1,n-1];
  DATA[EDITOR].mode='edit';load(EDITOR);
}
function acak(){
  E.obs={};var x,y;
)HTML";
    h += R"HTML(  for(x=0;x<E.w;x++)for(y=0;y<E.h;y++){
    if((x===E.start[0]&&y===E.start[1])||(x===E.goal[0]&&y===E.goal[1]))continue;
    if(Math.random()<0.22)E.obs[x+','+y]=1;
  }
  segarkan();
}
function contoh(){
  E.obs={};var n=E.w,y;
  for(y=0;y<n-3;y++)E.obs[Math.floor(n*0.3)+','+y]=1;
  for(y=3;y<n;y++)E.obs[Math.floor(n*0.6)+','+y]=1;
  delete E.obs[E.start[0]+','+E.start[1]];delete E.obs[E.goal[0]+','+E.goal[1]];
  segarkan();
}
function bukaEdit(){
  var S=DATA[EDITOR];S.w=E.w;S.h=E.h;S.mode='edit';
  S.frames=[{t:'edit',m:'',x:E.start[0],y:E.start[1],d:0,b:100,n:0,c:1,g:[E.goal[0],E.goal[1]],k:daftar(E.obs),a:[],s:[],ac:[]}];
  $('#eUk').value=String(E.w);ringkas();
}
function segarkan(){
  var S=DATA[EDITOR],F=S.frames[0];
  F.x=E.start[0];F.y=E.start[1];F.g=[E.goal[0],E.goal[1]];F.k=daftar(E.obs);
  tampil(0,true);ringkas();
}
function ringkas(){
  var n=0,k;for(k in E.obs)n++;
  $('#eInfo').innerHTML='Rintangan: <b>'+n+'</b> &middot; posisi awal <b>('+E.start[0]+', '+E.start[1]+')</b> &middot; tujuan <b>('+E.goal[0]+', '+E.goal[1]+')</b>';
}
function daftar(o){
  var r=[],k;
  for(k in o){var p=k.split(',');r.push([+p[0],+p[1]]);}
  r.sort(function(a,b){return a[0]-b[0]||a[1]-b[1];});
  return r;
}
function salinKeEditor(){
  var S=DATA[sk],L=S.frames[S.frames.length-1];
  E.w=S.w;E.h=S.h;E.obs={};
  L.a.forEach(function(c){E.obs[c[0]+','+c[1]]=1;});
  E.start=[S.frames[0].x,S.frames[0].y];E.goal=[L.g[0],L.g[1]];
  delete E.obs[E.start[0]+','+E.start[1]];delete E.obs[E.goal[0]+','+E.goal[1]];
  var opt=$('#eUk'),ada=false,k;
  for(k=0;k<opt.options.length;k++)if(+opt.options[k].value===E.w)ada=true;
  if(!ada){var o=document.createElement('option');o.value=E.w;o.textContent=E.w+' x '+E.h;opt.appendChild(o);}
  DATA[EDITOR].mode='edit';load(EDITOR);
}
function jalankanEditor(){
  var S=DATA[EDITOR];
  S.frames=simulasi(E,$('#eSen').value,Math.max(10,parseFloat($('#eBat').value)||100));
  S.mode='baca';S.deskripsi='Simulasi kustom: '+Object.keys(E.obs).length+' rintangan buatan sendiri, sensor '+$('#eSen').value+'.';
  load(EDITOR);setTimeout(play,300);
}

/* Port dari RobotOtonom.navigasiKeTujuan + PerencanaJalur (BFS) + SensorUltrasonik/LiDAR + ModulBaterai */
function simulasi(E,sensor,kap){
  var w=E.w,h=E.h,gx=E.goal[0],gy=E.goal[1],x=E.start[0],y=E.start[1],d=0;
  var DX=[0,1,0,-1],DY=[1,0,-1,0];
  var asli={},tahu={},k;
  for(k in E.obs)asli[k]=1;
  var level=kap,menyala=true,low=false,hidup=true;
  var sen=[],act=[],fr=[],langkah=0;
  function pct(){return level/kap*100;}
  function dalam(a,b){return a>=0&&a<w&&b>=0&&b<h;}
  function rec(t,m,n){fr.push({t:t,m:m,x:x,y:y,d:d,b:parseFloat(pct().toFixed(1)),n:n,c:hidup?1:0,g:[gx,gy],k:daftar(tahu),a:daftar(asli),s:sen.map(function(q){return q.nama;}),ac:act.slice()});}
  function pakai(j){level=Math.max(0,level-j);}
  function cekBat(){
    if(pct()<=10&&menyala){menyala=false;rec('cutoff','CUT-OFF! Robot dimatikan pada '+pct().toFixed(1)+'%',0);}
    else if(pct()<=20&&!low){low=true;rec('low','Peringatan low battery: '+pct().toFixed(1)+'%',0);}
  }
  function putar(a){if(!menyala||a===d)return;d=a;pakai(0.5);rec('putar','Putar menghadap '+['Utara','Timur','Selatan','Barat'][a],0);cekBat();}
  function gerak(a){
    if(!menyala)return false;
    var nx=x+DX[a],ny=y+DY[a];
    if(!dalam(nx,ny)){rec('tolak','Gerak ke ('+nx+','+ny+') ditolak: di luar batas grid',0);return false;}
    if(asli[nx+','+ny]){rec('tolak','Gerak ke ('+nx+','+ny+') ditolak: ada rintangan',0);return false;}
    x=nx;y=ny;langkah++;pakai(1.5);rec('maju','Maju ke ('+x+','+y+')',0);cekBat();return true;
  }
  function sinar(a,maks){
    for(var s=1;s<=maks;s++){var cx=x+DX[a]*s,cy=y+DY[a]*s;if(!dalam(cx,cy))break;if(asli[cx+','+cy])return[cx,cy];}
    return null;
  }
  function pindai(){
    var baru=0,teks=[];
    sen.forEach(function(q){
      var arr=[sinar(d,q.maks)];
      if(q.lidar){arr.push(sinar((d+3)%4,q.maks));arr.push(sinar((d+1)%4,q.maks));}
      arr.forEach(function(c){if(c&&!tahu[c[0]+','+c[1]]){tahu[c[0]+','+c[1]]=1;baru++;teks.push('rintangan baru dicatat di ('+c[0]+','+c[1]+') oleh '+q.nama);}});
    });
    if(baru>0)rec('temuan',teks.join('; '),baru);
    return baru;
  }
  function bfs(){
    var par={},q=[[x,y]],seen={},qi=0;seen[x+','+y]=1;
    while(qi<q.length){
      var c=q[qi++];
      if(c[0]===gx&&c[1]===gy){var j=[],cur=c;while(cur){j.push(cur);if(cur[0]===x&&cur[1]===y)break;cur=par[cur[0]+','+cur[1]];}return j.reverse();}
      for(var a=0;a<4;a++){
        var nx=c[0]+DX[a],ny=c[1]+DY[a],kk=nx+','+ny;
        if(dalam(nx,ny)&&!seen[kk]&&!tahu[kk]){seen[kk]=1;par[kk]=c;q.push([nx,ny]);}
      }
    }
    return null;
  }
  function tutup(){hidup=false;rec('tutup','Robot dihancurkan: sasis & baterai (komposisi) ikut hancur; '+sen.length+' sensor dan '+act.length+' aktuator (agregasi) hanya dilepas, tetap hidup',0);}
  // konfigurasi (agregasi)
  if(sensor!=='lidar'){sen.push({nama:'US-KUSTOM',maks:3,lidar:false});rec('konfig','Sensor US-KUSTOM dipasang (agregasi)',0);}
  if(sensor!=='ultrasonik'){sen.push({nama:'LIDAR-KUSTOM',maks:6,lidar:true});rec('konfig','Sensor LIDAR-KUSTOM dipasang (agregasi)',0);}
  act.push('Motor-Kustom');rec('konfig','Aktuator Motor-Kustom dipasang (agregasi)',0);
  rec('mulai','AMR-KUSTOM mulai navigasi ke ('+gx+','+gy+')',0);
  var iter=0,macet=0;
  while(!(x===gx&&y===gy)){
    if(!menyala){rec('gagal','Navigasi dihentikan: baterai habis (cut-off)',0);tutup();return fr;}
    if(++iter>500){rec('gagal','Navigasi dibatalkan: iterasi melebihi batas',0);tutup();return fr;}
    var j=bfs();
    if(!j||j.length<2){rec('gagal','Tidak ada jalur menuju tujuan',0);tutup();return fr;}
    var nx=j[1][0]-x,ny=j[1][1]-y,a;
    for(a=0;a<4;a++)if(DX[a]===nx&&DY[a]===ny)break;
    putar(a);
    if(!menyala)continue;
    if(pindai()>0)continue;
    if(gerak(d))macet=0;
    else if(++macet>=3){rec('gagal','Robot macet: rintangan tidak terdeteksi sensor',0);tutup();return fr;}
  }
  rec('tiba','Tujuan tercapai di ('+x+','+y+')',0);
  tutup();
  return fr;
}

function setBtn(){$('#bPlay').innerHTML=timer?'&#9208; Jeda':'&#9654; Putar';}
function stop(){if(timer){clearInterval(timer);timer=null;}setBtn();}
function play(){
  if(timer)return;
  var N=DATA[sk].frames.length;
  if(i>=N-1){tampil(0,true);}
  timer=setInterval(function(){
    if(i>=N-1){stop();return;}
    tampil(i+1,false);
  },520/speed);
  setBtn();
}
function ke(n){if(DATA[sk].editor&&DATA[sk].mode==='edit')return;stop();var N=DATA[sk].frames.length;tampil(Math.max(0,Math.min(N-1,n)),true);}

$('#bPlay').onclick=function(){if(timer)stop();else play();};
$('#bEdit').onclick=function(){DATA[EDITOR].mode='edit';load(EDITOR);};
$('#bSalin').onclick=salinKeEditor;
$('#bNext').onclick=function(){stop();var N=DATA[sk].frames.length;if(i<N-1)tampil(i+1,false);};
$('#bPrev').onclick=function(){ke(i-1);};
$('#bAwal').onclick=function(){ke(0);};
$('#bAkhir').onclick=function(){ke(DATA[sk].frames.length-1);};
$('#slider').oninput=function(){ke(parseInt(this.value,10));};
$('#kec').onchange=function(){speed=parseFloat(this.value);if(timer){stop();play();}};
$('#lihat').onchange=function(){$('#papan').classList.toggle('lihat',this.checked);};
$('#log').onclick=function(e){var t=e.target;while(t&&t!==this&&t.tagName!=='LI')t=t.parentNode;if(t&&t.getAttribute&&t.getAttribute('data-k')!==null)ke(parseInt(t.getAttribute('data-k'),10));};
document.addEventListener('keydown',function(e){
  if(e.target&&(e.target.tagName==='SELECT'||e.target.tagName==='INPUT'&&e.target.type==='text'))return;
  if(DATA[sk].editor&&DATA[sk].mode==='edit')return;
  if(e.code==='Space'){e.preventDefault();if(timer)stop();else play();}
  else if(e.code==='ArrowRight'){ke(i+1);}
  else if(e.code==='ArrowLeft'){ke(i-1);}
});

bangunEditor();
load(0);
if(!DATA[0].editor)setTimeout(play,700);
})();
</script>
</body>
</html>
)HTML";
    return h;
}
