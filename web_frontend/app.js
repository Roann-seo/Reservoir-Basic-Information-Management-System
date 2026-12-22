const BASE = "/api";

let role = "";
let allData = [];
let tableData = [];
let editingId = null;

const $ = id => document.getElementById(id);
const isAdmin = () => role === "admin";

/* ---------- 登录 ---------- */
async function doLogin(){
  const u = $("user").value.trim();
  const p = $("pwd").value.trim();
  if(!u || !p){ alert("请输入账号和密码"); return; }
  const res = await fetch(BASE + "/login", {
    method:"POST",
    headers:{"Content-Type":"application/json"},
    body: JSON.stringify({username:u, password:p})
  });
  const j = await res.json();
  if(j.code !== 0){ alert(j.msg || "登录失败"); return; }
  role = j.role;
  $("loginModal").classList.remove("show");
  $("mainWrap").style.display = "block";
  $("roleText").innerText = role === "admin" ? "管理员" : "查看者";
  if(!isAdmin()) $("navAdd").style.display = "none";
  await fetchAll();
}

/* ---------- 取全部 ---------- */
async function fetchAll(){
  const res = await fetch(BASE + "/reservoirs");
  const j = await res.json();
  allData = j.list || [];
  render(allData);
  updateStats();
}
async function loadAllData(){
  $("searchKey").value = "";
  await fetchAll();
}

/* ---------- 渲染表格 ---------- */
function render(list){
  tableData = list;
  const tb = $("tableBody");
  tb.innerHTML = "";
  if(!list || list.length === 0){
    tb.innerHTML = '<tr><td colspan="9" class="empty">没有匹配的水库数据</td></tr>';
    return;
  }
  list.forEach(r => {
    const tr = document.createElement("tr");
    if((r.normalWater - r.floodLimit) < 1) tr.className = "warn-row";
    const ops = isAdmin()
      ? '<button class="btn-mini" onclick="editRow(' + r.id + ')">修改</button> ' +
        '<button class="btn-mini btn-danger" onclick="delRow(' + r.id + ')">删除</button>'
      : '<span style="color:#9ca3af">只读</span>';
    tr.innerHTML = "<td>" + r.id + "</td><td>" + r.name + "</td><td>" + r.basin + "</td>" +
      "<td>" + r.capacity + "</td><td>" + r.floodLimit + "</td><td>" + r.normalWater + "</td>" +
      "<td>" + r.deadWater + "</td><td>" + r.buildYear + "</td><td>" + ops + "</td>";
    tb.appendChild(tr);
  });
}

/* ---------- 统计卡片 ---------- */
function updateStats(){
  $("statTotal").innerText = allData.length;
  $("statBasin").innerText = new Set(allData.map(r => r.basin)).size;
  $("statBig").innerText = allData.filter(r => r.capacity >= 1).length;
  $("statWarn").innerText = allData.filter(r => (r.normalWater - r.floodLimit) < 1).length;
}

/* ---------- 关键词模糊查询 ---------- */
function searchReservoir(){
  const k = $("searchKey").value.trim().toLowerCase();
  if(!k){ render(allData); return; }
  render(allData.filter(r =>
    r.name.toLowerCase().includes(k) ||
    r.basin.toLowerCase().includes(k) ||
    String(r.id).includes(k)
  ));
}

/* ---------- 按编号查（走 C++ 哈希表） ---------- */
async function searchById(){
  const id = $("searchId").value.trim();
  if(!id){ alert("请输入编号"); return; }
  const res = await fetch(BASE + "/search/id/" + encodeURIComponent(id));
  const j = await res.json();
  render(j.list || []);
}

/* ---------- 排序 ---------- */
async function doSort(mode){
  await fetch(BASE + "/sort", {
    method:"POST", headers:{"Content-Type":"application/json"},
    body: JSON.stringify({mode: mode})
  });
  await fetchAll();
}

/* ---------- 新增 / 修改 ---------- */
function openAddModal(){
  if(!isAdmin()){ alert("查看者无此权限"); return; }
  editingId = null;
  $("formTitle").innerText = "新增水库";
  ["f-id","f-name","f-basin","f-cap","f-flood","f-normal","f-dead","f-year"].forEach(i => $(i).value = "");
  $("formModal").classList.add("show");
}
function editRow(id){
  if(!isAdmin()){ alert("查看者无此权限"); return; }
  const r = allData.find(x => x.id === id);
  if(!r) return;
  editingId = id;
  $("formTitle").innerText = "修改水库：" + r.name;
  $("f-id").value = r.id;
  $("f-name").value = r.name;
  $("f-basin").value = r.basin;
  $("f-cap").value = r.capacity;
  $("f-flood").value = r.floodLimit;
  $("f-normal").value = r.normalWater;
  $("f-dead").value = r.deadWater;
  $("f-year").value = r.buildYear;
  $("formModal").classList.add("show");
}
function closeForm(){ $("formModal").classList.remove("show"); }

async function submitForm(){
  const data = {
    id: +$("f-id").value,
    name: $("f-name").value.trim(),
    basin: $("f-basin").value.trim(),
    capacity: +$("f-cap").value,
    floodLimit: +$("f-flood").value,
    normalWater: +$("f-normal").value,
    deadWater: +$("f-dead").value,
    buildYear: +$("f-year").value
  };
  if(!data.id || !data.name || !data.basin){ alert("编号、名称、流域不能为空"); return; }
  const res = await fetch(BASE + "/reservoir", {
    method: editingId === null ? "POST" : "PUT",
    headers:{"Content-Type":"application/json"},
    body: JSON.stringify(data)
  });
  const j = await res.json();
  alert(j.msg || "操作完成");
  if(j.code === 0){ closeForm(); await fetchAll(); }
}

/* ---------- 删除 ---------- */
async function delRow(id){
  if(!isAdmin()){ alert("查看者无此权限"); return; }
  if(!confirm("确认删除编号 " + id + " 的水库？")) return;
  const res = await fetch(BASE + "/reservoir/" + id, {method:"DELETE"});
  const j = await res.json();
  alert(j.msg || "删除完成");
  await fetchAll();
}

/* ---------- 预警 ---------- */
async function loadWarning(){
  const res = await fetch(BASE + "/warning");
  const j = await res.json();
  const list = j.list || [];
  const box = $("warnBox");
  if(list.length === 0){
    box.innerHTML = '<div style="color:#16a34a">当前没有预警水库</div>';
    return;
  }
  box.innerHTML = list.map(r =>
    '<div class="warn-item"><span><b>' + r.name + '</b>（' + r.basin +
    '）汛限 ' + r.floodLimit + ' m ／ 正常 ' + r.normalWater + ' m</span>' +
    '<span>缺口 ' + (r.normalWater - r.floodLimit).toFixed(1) + ' m</span></div>'
  ).join("");
}
function goWarning(){
  $("blockWarn").scrollIntoView({behavior:"smooth"});
  loadWarning();
}
function goSearch(){
  $("blockSearch").scrollIntoView({behavior:"smooth"});
  $("searchKey").focus();
}

/* ---------- 文件读写 ---------- */
async function loadFile(){
  const res = await fetch(BASE + "/file/load");
  const j = await res.json();
  alert(j.msg || "加载完成");
  await fetchAll();
}
async function saveFile(){
  const res = await fetch(BASE + "/file/save");
  const j = await res.json();
  alert(j.msg || "保存完成");
}

/* ---------- 导出 CSV ---------- */
function exportCSV(list, name){
  if(!list || list.length === 0){ alert("没有可导出的数据"); return; }
  const rows = [["编号","名称","流域","总库容(亿m³)","汛限水位(m)","正常蓄水位(m)","死水位(m)","建成年份"].join(",")];
  list.forEach(r => rows.push([r.id, r.name, r.basin, r.capacity, r.floodLimit,
    r.normalWater, r.deadWater, r.buildYear].join(",")));
  const blob = new Blob(["\uFEFF" + rows.join("\r\n")], {type:"text/csv;charset=utf-8"});
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url;
  a.download = (name || "水库报表") + ".csv";
  a.click();
  URL.revokeObjectURL(url);
}

/* ---------- 按流域导出 ---------- */
async function exportBasin(){
  const basin = $("expBasin").value.trim();
  if(!basin){ alert("请输入流域名称"); return; }
  const res = await fetch(BASE + "/export/basin", {
    method:"POST", headers:{"Content-Type":"application/json"},
    body: JSON.stringify({basin: basin})
  });
  const j = await res.json();
  const list = j.list || [];
  if(list.length === 0){ alert("该流域没有数据，检查名称是否一致（如 淮河流域）"); return; }
  exportCSV(list, basin + "报表");
}

/* ---------- 回车登录 ---------- */
document.addEventListener("keydown", e => {
  if(e.key === "Enter" && $("loginModal").classList.contains("show")) doLogin();
});
/* ---------- 顶部轮播 ---------- */
let slideIndex = 0;
let slideTimer = null;

function goSlide(i){
    const slides = document.querySelectorAll(".slide");
    const dots = document.querySelectorAll(".dot");
    if(slides.length === 0) return;
    slideIndex = (i + slides.length) % slides.length;
    slides.forEach((s, k) => s.classList.toggle("active", k === slideIndex));
    dots.forEach((d, k) => d.classList.toggle("active", k === slideIndex));
}

function startCarousel(){
    const slides = document.querySelectorAll(".slide");
    if(slides.length <= 1) return;
    if(slideTimer) clearInterval(slideTimer);
    slideTimer = setInterval(() => goSlide(slideIndex + 1), 4500);
}

window.addEventListener("load", startCarousel);
