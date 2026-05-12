#include <WiFi.h>
#include <WebServer.h>

// --- 1. Configuración de la Red Wi-Fi ---
const char* ssid = "ESP_E243F1"; // El nombre de la red que creará tu ESP32
const char* password = NULL;     // Sin contraseña para facilitar la conexión

// --- 2. Servidor Web ---
WebServer server(80); // El servidor se ejecutará en el puerto 80 (estándar para web)


// --- 3. Contenido de tu página web (index.html) ---
// Pega aquí TODO el contenido de tu archivo index.html, dentro de R"rawliteral(...)rawliteral";
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>LumenOS - Smart Light Control</title>
    <meta name="theme-color" content="#10a340">
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        /* === TU CSS INTACTO === */
        :root {
            --bg-color: #eef5ee;
            --card-bg: #f9fbf9;
            --text-main: #333;
            --text-muted: #888;
            --primary-green: #10a340;
            --danger-red: #ff4444;
            --bulb-off: #e0e0e0;
            --bulb-color: #ffdc3a; 
            --brightness: 1;
        }

        /* ... (El resto de tu CSS va aquí, no lo he borrado para no hacer el archivo gigante) ... */

    </style>
</head>
<body>

    <!-- ... (Todo tu HTML del body va aquí) ... -->

    <script>
        // ... (Todo tu JavaScript va aquí) ...
    </script>
</body>
</html>
)rawliteral";


// --- 4. Función para manejar la página principal ("/") ---
void handleRoot() {
  // Envía el contenido de la página web (que guardamos arriba) al navegador
  server.send(200, "text/html", INDEX_HTML);
}

// --- 5. Función para manejar los comandos de control ("/control") ---
void handleControl() {
  // Revisa si los parámetros 'pin' y 'state' existen en la URL (ej: /control?pin=26&state=1)
  if (server.hasArg("pin") && server.hasArg("state")) {
    int pin = server.arg("pin").toInt();
    int state = server.arg("state").toInt();

    pinMode(pin, OUTPUT);      // Configura el pin como salida
    digitalWrite(pin, state);  // Escribe el estado (HIGH/1 o LOW/0) en el pin

    server.send(200, "text/plain", "OK"); // Envía una respuesta de éxito
    Serial.printf("Comando recibido: Pin %d -> Estado %d\n", pin, state);
  } else {
    server.send(400, "text/plain", "Faltan parametros 'pin' o 'state'");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.softAP(ssid, password); // Inicia el ESP32 en modo Access Point
  IPAddress myIP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(myIP); // Esta es la IP que usarás en el navegador (usualmente 192.168.4.1)

  server.on("/", handleRoot);           // Cuando se pide la raíz "/", muestra la página web
  server.on("/control", handleControl); // Cuando se pide "/control", ejecuta la lógica de los LEDs
  server.begin(); // Inicia el servidor
}

void loop() {
  server.handleClient(); // Atiende constantemente las peticiones de los clientes (navegadores)
}