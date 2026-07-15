const int trigPin = 7;
const int echoPin = 6;
const int buzzerPin = 8;

long sure;
int mesafe;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  
  Serial.begin(9600); // Bilgisayardan mesafeyi izlemek istersen
}

void loop() {
  // 1. Ultrasonik sensör ile mesafe ölçümü yapılıyor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  sure = pulseIn(echoPin, HIGH);
  mesafe = sure * 0.0343 / 2; // Santimetreye çevirme formülü

  // Ölçüm hatalarını ve çok uzak mesafeleri filtrelemek için limit koyuyoruz
  if (mesafe > 100 || mesafe <= 0) {
    mesafe = 100; 
  }

  // Bilgisayar ekranına yazdır (Kontrol için)
  Serial.print("Mesafe: ");
  Serial.print(mesafe);
  Serial.println(" cm");

  // 2. Mesafeye göre ses ritmini ayarlama algoritması
  if (mesafe <= 5) {
    // ÇARPMAMAK İÇİN SON UYARI: 5 cm ve daha yakınsa SÜREKLİ (kesintisiz) ötsün
    tone(buzzerPin, 1000); // 1000 Hz frekansta sürekli ses
  } 
  else if (mesafe > 5 && mesafe <= 50) {
    // YAKINLAŞMA BÖLGESİ (5 cm ile 50 cm arası):
    // Dinamik gecikme süresi hesaplıyoruz. 
    // Mesafe azaldıkça "bekleme" süresi kısalacak, böylece bipleme hızlanacaktır.
    int beklemeSuresi = mesafe * 10; // Örn: 30 cm mesafede 300 ms, 10 cm mesafede 100 ms bekler.

    tone(buzzerPin, 1000); // Bip sesini başlat
    delay(50);             // Sesin duyulması için çok kısa bir süre çal (50 ms)
    noTone(buzzerPin);     // Sesi kes
    
    delay(beklemeSuresi);  // Mesafeye göre hesaplanan dinamik süre kadar sessiz bekle
  } 
  else {
    // GÜVENLİ BÖLGESİ: 50 cm'den uzaksa hiç ses çıkmasın
    noTone(buzzerPin);
    delay(100); // Kararlı çalışma gecikmesi
  }
}