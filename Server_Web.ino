#include <pgmspace.h>

const char ACUARIO_HTML[] PROGMEM = R"ACUARIOHTML(
<!DOCTYPE html><html><head><meta charset='UTF-8'>
<meta name='viewport' content='width=device-width,initial-scale=1'>
<title>🐟 Control Acuario Inteligente</title><style>
body{font-family:'Segoe UI',Arial,sans-serif;margin:0;padding:20px;background-color:#1e2124;color:#dcdcdc;display:flex;flex-direction:column;align-items:center;}
h1{font-size:24px;text-align:center;margin:0 0 20px;color:#8bc34a;font-weight:600;text-transform:uppercase;letter-spacing:1px;}
.container{width:calc(100vw - 40px);max-width:400px;}
.card{background-color:#2c2f33;border-radius:12px;padding:20px;margin-bottom:20px;box-shadow:0 4px 10px rgba(0,0,0,0.3);transition:transform 0.2s ease,box-shadow 0.2s ease;}
.card:hover{transform:translateY(-3px);box-shadow:0 6px 15px rgba(0,0,0,0.4);}
.card-title{font-size:18px;margin-top:0;margin-bottom:10px;border-bottom:1px solid #3c3f44;padding-bottom:10px;color:#ffffff;display:flex;align-items:center;}
.card-title::before{content:'';display:inline-block;margin-right:8px;font-size:20px;line-height:1;}
.card-light .card-title::before{content:'💡';}.card-air .card-title::before{content:'💨';}.card-feed .card-title::before{content:'🐟';}.card-config .card-title::before{content:'⚙️';}.card-stats .card-title::before{content:'📊';}.card-system .card-title::before{content:'🔧';}
p{margin:0 0 15px;font-size:15px;line-height:1.4;}
.btn{border:none;border-radius:8px;padding:12px 18px;font-size:14px;font-weight:600;cursor:pointer;display:block;box-sizing:border-box;width:100%;margin:10px auto 0;transition:background-color 0.2s ease,transform 0.1s ease;text-transform:uppercase;text-align:center;}
.btn:active{transform:translateY(1px);}
.btn-success{background-color:#43b581;color:#fff;}.btn-success:hover{background-color:#368e67;}
.btn-danger{background-color:#f04747;color:#fff;}.btn-danger:hover{background-color:#cc3c3c;}
.btn-warning{background-color:#faa61a;color:#fff;}.btn-warning:hover{background-color:#d48f14;}
.btn-info{background-color:#5865f2;color:#fff;}.btn-info:hover{background-color:#4752c4;}
.btn-secondary{background-color:#72767d;color:#fff;}.btn-secondary:hover{background-color:#5c6065;}
.btn-primary{background-color:#43b581;color:#fff;}.btn-primary:hover{background-color:#368e67;}
.status{font-weight:bold;}.status-on{color:#43b581;}.status-off{color:#f04747;}
.timestamp{text-align:center;font-size:13px;color:#a3a6aa;margin-bottom:20px;border-bottom:1px solid #3c3f44;padding-bottom:15px;}
.button-group{display:flex;gap:10px;margin-top:10px;}
.button-group .btn{margin:0;padding:10px;font-size:12px;flex:1;}
.footer{text-align:center;font-size:11px;color:#72767d;margin-top:20px;}
</style></head><body><div class='container'>
<h1>🐟 Control Acuario Inteligente</h1>
<p class='timestamp'><strong>%HORA%</strong> | Sistema Activo</p>
<div class='card card-light'><h2 class='card-title'>Iluminación</h2><p>Estado: %LUZ_ESTADO%</p>%LUZ_BOTON%</div>
<div class='card card-air'><h2 class='card-title'>Aireación</h2><p>Estado: %AIRE_ESTADO%</p>%AIRE_BOTON%</div>
<div class='card card-feed'><h2 class='card-title'>Alimentación</h2><p>Estado: LISTO</p><button class='btn btn-primary' onclick='alimentar()'>ALIMENTAR PECES</button></div>
<div class='card card-config'><h2 class='card-title'>Configuración</h2><p>Horario: %HORARIO%</p><div style='text-align:center;'><p>Hora: %HORA%</p></div><button class='btn btn-info' onclick='actualizarHora()'>ACTUALIZAR HORA</button></div>
<div class='card card-stats'><h2 class='card-title'>Resumen</h2><p>Comida: <strong>%COMIDA_CUENTA%</strong> | Aire: <strong>%AIRE_CUENTA%</strong> | Luz: <strong>%LUZ_CUENTA%</strong></p></div>
<div class='card card-system'><h2 class='card-title'>Herramientas del Sistema</h2><div class='button-group'><button class='btn btn-secondary' onclick='actualizarHora()'>🔄 SYNC HORA</button><button class='btn btn-danger' onclick='resetearSistema()'>⚡ REINICIAR</button></div></div>
<script>
function showLoading(e){e.style.opacity='0.6';e.style.pointerEvents='none';e.innerHTML='...'}
function toggleLuz(on){const b=event.target;showLoading(b);fetch(on?'/encenderLuz':'/apagarLuz').then(()=>setTimeout(()=>location.reload(),500))}
function toggleAire(on){const b=event.target;showLoading(b);fetch(on?'/encenderAire':'/apagarAire').then(()=>setTimeout(()=>location.reload(),500))}
function alimentar(){const b=event.target;showLoading(b);fetch('/Alimentar').then(()=>{b.innerHTML='✓';setTimeout(()=>location.reload(),1700)})}
function actualizarHora(){const b=event.target;b.style.transition='all 0.3s ease';b.style.opacity='0.7';b.style.pointerEvents='none';b.style.transform='scale(0.95)';b.innerHTML='⏳ ACTUALIZANDO...';fetch('/ActualizaHora').then(()=>{b.innerHTML='✅ ACTUALIZADO';b.style.transform='scale(1)';setTimeout(()=>location.reload(),400);}).catch(()=>{b.innerHTML='❌ ERROR';b.style.opacity='1';setTimeout(()=>location.reload(),1500);});}
function resetearSistema(){if(confirm('¿Reiniciar sistema?')){const b=event.target;showLoading(b);fetch('/reset').then(()=>{alert('Reiniciando... 15s');setTimeout(()=>location.reload(),15000)})}}
</script>
<div class='footer'>Sistema de Acuario por AQUI_TU_DOMINIO - Actualizado por AQUI_TU_NOMBRE</div></div></body></html>
)ACUARIOHTML";

String horaInterfaz() {
  if (hourS.length() > 0) return hourS;
  if (hora.length() > 0) return hora;
  if (horaVirtual.length() > 0) return horaVirtual;
  return F("--:--:--");
}

String procesarInterfaz(const String& variable) {
  if (variable == F("HORA")) return horaInterfaz();
  if (variable == F("LUZ_ESTADO")) return estadoDelLED ? F("<span class='status status-on'>ENCENDIDA</span>") : F("<span class='status status-off'>APAGADA</span>");
  if (variable == F("LUZ_BOTON")) return estadoDelLED ? F("<button class='btn btn-danger' onclick='toggleLuz(false)'>APAGAR LUZ</button>") : F("<button class='btn btn-success' onclick='toggleLuz(true)'>ENCENDER LUZ</button>");
  if (variable == F("AIRE_ESTADO")) return estadoDelLED1 ? F("<span class='status status-on'>ENCENDIDO</span>") : F("<span class='status status-off'>APAGADO</span>");
  if (variable == F("AIRE_BOTON")) return estadoDelLED1 ? F("<button class='btn btn-danger' onclick='toggleAire(false)'>APAGAR AIRE</button>") : F("<button class='btn btn-success' onclick='toggleAire(true)'>ENCENDER AIRE</button>");
  if (variable == F("HORARIO")) return estadoDelLED2 ? F("<span class='status status-on'>INVIERNO (-4 UTC) - AUTOMÁTICO</span>") : F("<span class='status status-off'>VERANO (-3 UTC) - AUTOMÁTICO</span>");
  if (variable == F("COMIDA_CUENTA")) return String(ComidaCuenta);
  if (variable == F("AIRE_CUENTA")) return String(AireCuenta);
  if (variable == F("LUZ_CUENTA")) return String(LuzCuenta);
  return String();
}

void enviarInterfaz(AsyncWebServerRequest *request) {
  AsyncWebServerResponse *response = request->beginResponse_P(200, "text/html; charset=utf-8", ACUARIO_HTML, procesarInterfaz);
  response->addHeader("Cache-Control", "no-store, no-cache, must-revalidate, max-age=0");
  request->send(response);
}
