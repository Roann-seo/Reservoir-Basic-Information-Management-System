const BASE = "http://127.0.0.1:8080/api";
let role = "";

function render(list){
  const tb = document.getElementById("tableBody");
  tb.innerHTML = "";
  list.forEach(r=>{
    const tr = document.createElement("tr");
    tr.innerHTML = `
      <td>${r.id}</td>
      <td>${r.name}</td>
      <td>${r.basin}</td>
      <td>${r.capacity}</td>
      <td>${r.floodLimit}</td>
      <td>${r.normalWater}</td>
      <td>${r.deadWater}</td>
      <td>${r.buildYear}</td>
      <td>
        ${role==="admin"?`<button onclick="del(${r.id})">删除</button>`:"无权限"}
      </td>
    `;
    tb.appendChild(tr);
  })
}

async function fetchAll(){
  const res = await fetch(`${BASE}/reservoirs`);
  const json = await res.json();
  render(json.list);
}

//登录
document.getElementById("btnLogin").onclick = async ()=>{
  const u = document.getElementById("user").value;
  const p = document.getElementById("pwd").value;
  const r = await fetch(`${BASE}/login`,{
    method:"POST",
    headers:{"Content-Type":"application/json"},
    body:JSON.stringify({username:u,password:p})
  });
  const j = await r.json();
  if(j.code===0){
    role = j.role;
    document.getElementById("roleText").innerText = role;
    document.getElementById("loginModal").style.display="none";
    document.getElementById("mainWrap").style.display="block";
    fetchAll();
    //普通查看者隐藏管理按钮
    if(role==="viewer"){
      document.getElementById("btnAdd").style.display="none";
      document.getElementById("btnUpdate").style.display="none";
    }
  }else alert(j.msg);
}

//新增
document.getElementById("btnAdd").onclick = async ()=>{
  const data = {
    id:+document.getElementById("f-id").value,
    name:document.getElementById("f-name").value,
    basin:document.getElementById("f-basin").value,
    capacity:+document.getElementById("f-cap").value,
    floodLimit:+document.getElementById("f-flood").value,
    normalWater:+document.getElementById("f-normal").value,
    deadWater:+document.getElementById("f-dead").value,
    buildYear:+document.getElementById("f-year").value
  };
  const res = await fetch(`${BASE}/reservoir`,{
    method:"POST",headers:{"Content-Type":"application/json"},body:JSON.stringify(data)
  });
  const j = await res.json();
  alert(j.msg); fetchAll();
};

//修改
document.getElementById("btnUpdate").onclick = async ()=>{
  const data = {
    id:+document.getElementById("f-id").value,
    name:document.getElementById("f-name").value,
    basin:document.getElementById("f-basin").value,
    capacity:+document.getElementById("f-cap").value,
    floodLimit:+document.getElementById("f-flood").value,
    normalWater:+document.getElementById("f-normal").value,
    deadWater:+document.getElementById("f-dead").value,
    buildYear:+document.getElementById("f-year").value
  };
  const res = await fetch(`${BASE}/reservoir`,{
    method:"PUT",headers:{"Content-Type":"application/json"},body:JSON.stringify(data)
  });
  const j = await res.json();
  alert(j.msg); fetchAll();
};

//删除
window.del = async (id)=>{
  if(!confirm("确认删除？")) return;
  const res = await fetch(`${BASE}/reservoir/${id}`,{method:"DELETE"});
  const j = await res.json();
  alert(j.msg); fetchAll();
};

//哈希按编号查
document.getElementById("searchById").onclick = async ()=>{
  const id = document.getElementById("sid").value;
  const res = await fetch(`${BASE}/search/id/${id}`);
  const j = await res.json(); render(j.list);
};

//折半查找：名称/流域
document.getElementById("btnSearch").onclick = async ()=>{
  const type = document.getElementById("searchType").value;
  const key = document.getElementById("skey").value;
  const res = await fetch(`${BASE}/search`,{
    method:"POST",headers:{"Content-Type":"application/json"},
    body:JSON.stringify({type,key})
  });
  const j = await res.json(); render(j.list);
};
document.getElementById("btnReset").onclick = fetchAll;

//排序按钮
document.querySelectorAll("[data-sort]").forEach(btn=>{
  btn.onclick = async ()=>{
    const mode = btn.dataset.sort;
    await fetch(`${BASE}/sort`,{
      method:"POST",headers:{"Content-Type":"application/json"},
      body:JSON.stringify({mode})
    });
    fetchAll();
  }
})

//加载保存文件
document.getElementById("btnLoad").onclick = async ()=>{await fetch(`${BASE}/file/load`);fetchAll();alert("加载完成");};
document.getElementById("btnSave").onclick = async ()=>{await fetch(`${BASE}/file/save`);alert("保存完成");};

//预警
document.getElementById("btnWarning").onclick = async ()=>{
  const res = await fetch(`${BASE}/warning`);
  const j = await res.json(); render(j.list);
};

//统计（你补好后端统计接口后生效）
document.getElementById("btnStat").onclick = async ()=>{
  const res = await fetch(`${BASE}/stat`);
  const j = await res.json();
  alert(JSON.stringify(j,null,2));
};

//导出流域报表
document.getElementById("btnExport").onclick = async ()=>{
  const basin = document.getElementById("expBasin").value;
  const res = await fetch(`${BASE}/export/basin`,{
    method:"POST",headers:{"Content-Type":"application/json"},
    body:JSON.stringify({basin})
  });
  const j = await res.json();
  //前端把列表拼成txt下载
  let text = "流域水库报表\n";
  j.list.forEach(r=>{
    text += `${r.id},${r.name},${r.basin},${r.capacity},${r.floodLimit},${r.normalWater},${r.deadWater},${r.buildYear}\n`;
  })
  const blob = new Blob([text],{type:"text/plain"});
  const url = URL.createObjectURL(blob);
  const a = document.createElement("a");
  a.href = url; a.download = "basin_report.txt"; a.click();
};
