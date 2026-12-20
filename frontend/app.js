const $ = id => document.getElementById(id);
let habits = [], priorityOrder = [], editingId = null, currentView = "dashboard", busy = false, retryTimer = null;
const priorityName = {1:"High", 2:"Medium", 3:"Low"};
const icons = ["✦","◈","☀","⌁","♡","✿"];

// If the page is opened from the C++ server (port 3000) use relative URLs.
// If it was opened some other way (double-click, VS Code Live Server) talk to the C++ server directly.
const API_BASE = (location.protocol.startsWith("http") && location.port === "3000") ? "" : "http://localhost:3000";

class NetworkError extends Error {}

async function api(path, data) {
  // POST bodies are sent as text/plain so the browser never needs a CORS preflight
  // (the C++ server parses the JSON text itself and ignores the content type).
  const options = data === undefined ? {} : {method:"POST", headers:{"Content-Type":"text/plain;charset=UTF-8"}, body:JSON.stringify(data)};
  const ctrl = new AbortController();
  const timer = setTimeout(() => ctrl.abort(), 10000);
  let response;
  try { response = await fetch(API_BASE + path, {...options, signal:ctrl.signal}); }
  catch (e) { throw new NetworkError("Cannot reach the C++ server. Make sure habit_web_backend.exe is running."); }
  finally { clearTimeout(timer); }
  let result;
  try { result = await response.json(); }
  catch (e) { throw new Error("The server sent an unexpected reply."); }
  if (!response.ok || result.ok === false) throw new Error(result.message || result.error || "Request failed");
  return result;
}

function toast(message){const t=$("toast");t.textContent=message;t.classList.add("show");clearTimeout(toast.timer);toast.timer=setTimeout(()=>t.classList.remove("show"),2600)}
function esc(s){return String(s).replace(/[&<>"']/g,c=>({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]))}
// strip control characters (tabs/newlines pasted into a field) so they cannot break the C++ side's JSON
function clean(s){return String(s).replace(/[\u0000-\u001f\u007f]+/g," ").trim()}

function scheduleRetry(){clearTimeout(retryTimer);retryTimer=setTimeout(()=>refresh().catch(()=>{}),3000)}
function fail(e){
  if(e instanceof NetworkError){showBanner(e.message+" Open http://localhost:3000 once it is running. Retrying automatically…");scheduleRetry()}
  toast(e.message);
}
function showBanner(msg){$("bannerText").textContent=msg;$("banner").classList.remove("hidden")}
function hideBanner(){$("banner").classList.add("hidden")}

async function refresh(){
  let data;
  try { data = await api("/api/state"); }
  catch (e) {
    if (e instanceof NetworkError) { fail(e); return; }
    throw e;
  }
  hideBanner();
  habits=data.habits||[]; priorityOrder=data.priorityOrder||[];
  const stats=data.stats||{};
  $("totalStat").textContent=stats.total||0;$("dailyStat").textContent=stats.daily||0;$("weeklyStat").textContent=stats.weekly||0;$("streakStat").textContent=stats.streaks||0;$("heroCount").textContent=stats.total||0;
  const username=data.username||"Guest";$("sideUser").textContent=username;$("avatar").textContent=username.charAt(0).toUpperCase();
  renderHabits();renderPriority();
}

// The C++ code only lets a habit be completed once per 24 h (daily) or 7 days (weekly).
// Mirror that rule so the button explains itself instead of failing with an error.
function cooldownLeft(h){
  if(!h.lastCompleted) return 0;
  const span = h.type==="Weekly" ? 604800 : 86400;
  return Math.max(0, h.lastCompleted + span - Math.floor(Date.now()/1000));
}
function fmtWait(sec){
  const mins=Math.max(1,Math.ceil(sec/60)), d=Math.floor(mins/1440), hr=Math.floor(mins%1440/60), m=mins%60;
  if(d) return d+"d "+hr+"h";
  if(hr) return hr+"h "+m+"m";
  return m+"m";
}

function habitCard(h){
  const pct=Math.min(100,h.progress||0), priority=priorityName[h.priority]||"Medium", wait=cooldownLeft(h);
  const action = wait>0
    ? `<button class="complete-btn done" disabled>✓ Done · available again in ${fmtWait(wait)}</button>`
    : `<button class="complete-btn" onclick="completeHabit(${h.id})">✓ Mark complete</button>`;
  return `<article class="habit-card"><div class="habit-top"><div class="habit-symbol">${icons[(h.id-1)%icons.length]}</div><div class="habit-actions"><button class="mini-btn" onclick="openEdit(${h.id})" title="Edit">✎</button><button class="mini-btn" onclick="deleteHabit(${h.id})" title="Delete">×</button></div></div><h3>${esc(h.name)}</h3><div class="habit-meta">${esc(h.category)} · ${esc(h.type)} habit</div><div class="pills"><span class="pill ${priority.toLowerCase()}">${priority} priority</span><span class="pill">${h.streak} ${h.type==="Weekly"?"week":"day"} streak</span></div><div class="progress-head"><span>Goal progress</span><b>${pct}%</b></div><div class="progress"><i style="width:${pct}%"></i></div>${action}</article>`;
}

// Habits in the order the C++ priority queue returns them (names can repeat, so match by unused id)
function sortedByPriority(){
  const used=new Set(), out=[];
  priorityOrder.forEach(n=>{
    const h=habits.filter(x=>x.name===n&&!used.has(x.id)).sort((a,b)=>a.priority-b.priority||a.id-b.id)[0];
    if(h){used.add(h.id);out.push(h)}
  });
  habits.forEach(h=>{if(!used.has(h.id))out.push(h)});
  return out;
}

function renderHabits(){
  let list=habits;
  if(currentView==="habits"){$("pageTitle").textContent="Your habits";$("sectionTitle").textContent="All your habits"}
  else if(currentView==="dashboard"){$("pageTitle").textContent="Good to see you.";$("sectionTitle").textContent="Your habits";list=habits.slice(0,4)}
  else if(currentView==="priority"){$("pageTitle").textContent="Priority board";$("sectionTitle").textContent="All habits by priority";list=sortedByPriority()}
  else {$("pageTitle").textContent="Daily task queue"}
  $("prioritySection").classList.toggle("hidden",currentView!=="priority");
  $("queueSection").classList.toggle("hidden",currentView!=="queue");
  $("habitGrid").classList.toggle("hidden",currentView==="queue");
  $("habitsHead").classList.toggle("hidden",currentView==="queue");
  $("habitGrid").innerHTML=list.length?list.map(habitCard).join(""):`<div class="empty"><b>No habits yet</b>Start building your routine by adding your first habit.<br><br><button class="primary" onclick="openAdd()">＋ Add your first habit</button></div>`;
  $("viewAll").style.display=currentView==="dashboard"?"inline":"none";
}
function renderPriority(){
  const names=["High","Medium","Low"], ordered=sortedByPriority();
  $("priorityGrid").innerHTML=names.map((name,i)=>{const col=ordered.filter(h=>h.priority===i+1);return `<div class="priority-col"><h3>${name} priority</h3>${col.map(h=>`<p>${esc(h.name)} <small>· ${esc(h.type)}</small></p>`).join("")||"<p>No habits in this group.</p>"}</div>`}).join("");
}

function openAdd(){editingId=null;$("modalTitle").textContent="Add a habit";$("submitHabit").textContent="Save habit";$("habitForm").reset();$("habitGoal").value=5;$("formError").textContent="";$("habitModal").classList.remove("hidden");$("habitName").focus()}
function openEdit(id){const h=habits.find(x=>x.id===id);if(!h)return;editingId=id;$("modalTitle").textContent="Edit habit";$("submitHabit").textContent="Update habit";$("habitName").value=h.name;$("habitCategory").value=h.category;$("habitType").value=h.type==="Daily"?1:2;$("habitGoal").value=h.goal;$("habitPriority").value=h.priority;$("formError").textContent="";$("habitModal").classList.remove("hidden");$("habitName").focus()}
function closeModal(){$("habitModal").classList.add("hidden")}

async function saveHabit(e){
  e.preventDefault();
  if(busy) return;
  const data={name:clean($("habitName").value),category:clean($("habitCategory").value),type:Number($("habitType").value),goal:Math.floor(Number($("habitGoal").value)),priority:Number($("habitPriority").value)};
  if(!data.name||!data.category){$("formError").textContent="Please fill in the habit name and category.";return}
  if(!(data.goal>=1)){$("formError").textContent="Goal must be at least 1.";return}
  busy=true;$("submitHabit").disabled=true;
  try{const result=await api(editingId?"/api/edit":"/api/add",editingId?{...data,id:editingId}:data);closeModal();await refresh();toast(result.message||"Saved successfully.")}
  catch(err){$("formError").textContent=err.message;if(err instanceof NetworkError)fail(err)}
  finally{busy=false;$("submitHabit").disabled=false}
}
async function completeHabit(id){try{const r=await api("/api/complete",{id});await refresh();toast(r.message)}catch(e){fail(e)}}
async function deleteHabit(id){if(!confirm("Delete this habit?"))return;try{const r=await api("/api/delete",{id});await refresh();toast(r.message)}catch(e){fail(e)}}
async function action(path){try{const r=await api(path,{});await refresh();toast(r.message)}catch(e){fail(e)}}
async function changeUser(){
  const current=$("sideUser").textContent;
  const name=prompt("Enter your name:",current==="Guest"?"":current);
  if(name===null) return;
  const username=clean(name);
  if(!username){toast("Please enter a username.");return}
  try{const r=await api("/api/user",{username});await refresh();toast(r.message)}catch(e){fail(e)}
}
function switchView(view){currentView=view;document.querySelectorAll(".nav[data-view]").forEach(b=>b.classList.toggle("active",b.dataset.view===view));renderHabits()}

document.querySelectorAll(".nav[data-view]").forEach(b=>b.addEventListener("click",()=>switchView(b.dataset.view)));
$("addBtn").addEventListener("click",openAdd);$("closeModal").addEventListener("click",closeModal);$("habitModal").addEventListener("click",e=>{if(e.target===$("habitModal"))closeModal()});$("habitForm").addEventListener("submit",saveHabit);
document.addEventListener("keydown",e=>{if(e.key==="Escape")closeModal()});
$("undoBtn").addEventListener("click",()=>action("/api/undo"));$("redoBtn").addEventListener("click",()=>action("/api/redo"));$("saveBtn").addEventListener("click",()=>action("/api/save"));$("viewAll").addEventListener("click",()=>switchView("habits"));
$("userChip").addEventListener("click",changeUser);$("userChip").addEventListener("keydown",e=>{if(e.key==="Enter"||e.key===" "){e.preventDefault();changeUser()}});
$("retryBtn").addEventListener("click",()=>refresh().catch(fail));
$("createQueue").addEventListener("click",async()=>{try{const r=await api("/api/queue/create",{});$("queueMessage").textContent=r.message;toast(r.message)}catch(e){fail(e)}});
$("nextQueue").addEventListener("click",async()=>{try{const r=await api("/api/queue/next",{});$("queueMessage").textContent=r.message;toast(r.message)}catch(e){$("queueMessage").textContent=e.message;fail(e)}});
$("dateText").textContent=new Intl.DateTimeFormat("en",{weekday:"long",month:"long",day:"numeric"}).format(new Date()).toUpperCase();
// re-enable "Mark complete" buttons when a cooldown ends
setInterval(()=>{if(habits.length)renderHabits()},60000);
refresh().catch(fail);
