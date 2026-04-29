function analyze(){

let code = document.getElementById("code").value;

fetch("http://localhost:3000/analyze",{
method:"POST",
headers:{
"Content-Type":"application/json"
},
body:JSON.stringify({code:code})
})
.then(res=>res.text())
.then(data=>{
document.getElementById("output").textContent=data;
});

}