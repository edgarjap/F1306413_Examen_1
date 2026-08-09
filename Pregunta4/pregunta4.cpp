// config pines GPIO
#define PIN_LED_R 27    // gpio color Rojo
#define PIN_LED_G 26    // gpio color Verde
#define PIN_LED_B 25    // gpio color Azul
#define PIN_POTENCIOMETRO 34  //  ADC  potenciómetro
#define PIN_SW1 18      // gpio botón SW1
#define PIN_SW2 17      // gpio botón SW2

#define ADC_MAX 4095
#define TIEMPO_MIN 1000   // 1 seg
#define TIEMPO_MAX 4000   // 4 seg
#define NUM_PARPADEOS 3
int tiempoRetardo = 0;
bool secuenciaActiva = false;


void configurarPines();          // funcion
int leerPotenciómetro();
int calcularTiempoRetardo(int valorADC);
void secuenciaColores(int opcion);
void parpadearColor(int pinColor, int tiempo);
void mostrarInformacion(int opcion, int valorADC, int tiempo);
void apagarLED();

void setup() {
    // Iniciar comunicación serial
    Serial.begin(115200);
    delay(100);
    
    // Configurar pines
    configurarPines();
    
    Serial.println("inicio control LED RGB");
    Serial.println("pulse SW1 o SW2 )");
    Serial.println("===================================================");
}

void loop() {
    int estadoSW1 = digitalRead(PIN_SW1);  // Leer estado del pulsador
    int estadoSW2 = digitalRead(PIN_SW2);
    
    
    static int estadoAnteriorSW1 = HIGH; // algun pulsador accionado
    static int estadoAnteriorSW2 = HIGH;
    
    // Detectar flanco de bajada para SW1
    if (estadoAnteriorSW1 == HIGH && estadoSW1 == LOW && !secuenciaActiva) {
        secuenciaActiva = true;
        Serial.println("\npulsador SW1 presionado");
        secuenciaColores(1);                // rojo verde  azul
        secuenciaActiva = false;
        Serial.println("Secuencia finalizada. Esperando nueva acción...\n");
    }
    
    // Detectar flanco de bajada para SW2
    if (estadoAnteriorSW2 == HIGH && estadoSW2 == LOW && !secuenciaActiva) {
        secuenciaActiva = true;
        Serial.println("\npulsador SW2 presionado");
        secuenciaColores(2);  // azul verde rojo
        secuenciaActiva = false;
        Serial.println("fin de secuencia. pulse boton\n");
    }
    
    estadoAnteriorSW1 = estadoSW1;
    estadoAnteriorSW2 = estadoSW2;
    //delay(50);
}

void configurarPines() {
    pinMode(PIN_LED_R, OUTPUT);
    pinMode(PIN_LED_G, OUTPUT);
    pinMode(PIN_LED_B, OUTPUT);
    pinMode(PIN_SW1, INPUT_PULLUP);  
    pinMode(PIN_SW2, INPUT_PULLUP); 
    pinMode(PIN_POTENCIOMETRO, INPUT);
    
    apagarLED();
}

int leerPotenciómetro() {
    return analogRead(PIN_POTENCIOMETRO);
}
// calculo ADC (0-4095) tiempo 1000-4000 ms
int calcularTiempoRetardo(int valorADC) {   
    int tiempo = map(valorADC, 0, ADC_MAX, TIEMPO_MIN, TIEMPO_MAX);
    return tiempo;
}

void secuenciaColores(int opcion) {
  //int prueba
    //int valor = 4095
    int valorADC = leerPotenciómetro();
    tiempoRetardo = calcularTiempoRetardo(valorADC);
    
    // mostrar información en el monitor serial mostrarInformacion(opcion, valorADC, tiempoRetardo);
    
    Serial.print("Tiempo de retardo: ");
    Serial.print(tiempoRetardo);
    Serial.println(" ms");
    Serial.println("Iniciando secuencia...\n");
    
    // secuencia según el botón 
    if (opcion == 1) {
        // SW1 - rojo verde azul
        parpadearColor(PIN_LED_R, tiempoRetardo);
        delay(50);
        parpadearColor(PIN_LED_G, tiempoRetardo);
        delay(50);
        parpadearColor(PIN_LED_B, tiempoRetardo);
    } else if (opcion == 2) {
        // SW2 azul verde rojo
        parpadearColor(PIN_LED_B, tiempoRetardo);
        delay(50);
        parpadearColor(PIN_LED_G, tiempoRetardo);
        delay(50);
        parpadearColor(PIN_LED_R, tiempoRetardo);
    }
    
    apagarLED();
}

void parpadearColor(int pinColor, int tiempo) {
    // Identificar el color para mostrar en el monitor
    String nombreColor;
    if (pinColor == PIN_LED_R) nombreColor = "ROJO";
    else if (pinColor == PIN_LED_G) nombreColor = "VERDE";
    else if (pinColor == PIN_LED_B) nombreColor = "AZUL";
    
    Serial.print("Color: ");
    Serial.print(nombreColor);
    Serial.println(" - Parpadeando...");
    
    // parpadeo
    for (int i = 0; i < NUM_PARPADEOS; i++) {
        // encender LED
        digitalWrite(pinColor, HIGH);
        Serial.print("  Parpadeo ");
        Serial.print(i + 1);
        Serial.print(" - Encendido (");
        Serial.print(tiempo);
        Serial.println(" ms)");
        delay(tiempo);
        
        // apagar LED
        digitalWrite(pinColor, LOW);
        Serial.print("  parpadeo ");
        Serial.print(i + 1);
        Serial.print(" - apagado (");
        Serial.print(tiempo);
        Serial.println(" ms)");
        delay(tiempo);
    }
    
    
    digitalWrite(pinColor, LOW);
    
    Serial.print("fin del color ");
    Serial.println(nombreColor);
    Serial.println();
}

void mostrarInformacion(int opcion, int valorADC, int tiempo) {
    Serial.println("secuencia");
    Serial.print("boton presionado: SW");
    Serial.println(opcion);
    Serial.print("valor del potenciómetro (ADC): ");
    Serial.println(valorADC);
    Serial.print("tiempo de retardo calculado: ");
    Serial.print(tiempo);
    Serial.println(" ms");
    Serial.println("=====================================");
}

void apagarLED() {
    digitalWrite(PIN_LED_R, LOW);
    digitalWrite(PIN_LED_G, LOW);
    digitalWrite(PIN_LED_B, LOW);
}