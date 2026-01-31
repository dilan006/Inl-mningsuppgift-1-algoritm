Embedded Event Logger

Ett enkelt terminalprogram i C++ för kursen Algoritmer, datastrukturer och design patterns. Programmet uppfyller kraven för Godkänt (G).

Bygga

g++ -Wall -Wextra *.cpp -o eventlogger

Köra

./eventlogger

Kommandon
	•	tick <n> – skapa och bearbeta n events
	•	print – skriv ut loggen
	•	sort insertion – sortera loggen på timestamp
	•	find <sensorId> – hitta events för en sensor
	•	alarms – visa aktiva larm
	•	help – visa hjälp
	•	exit – avsluta programmet

Exempel

tick 5
print
alarms
exit

Kort beskrivning

Events skapas och läggs först i en kö (ringbuffer). En event loop tar events från kön och sparar dem i en logg (dynamisk array). Loggen kan sorteras och sökas igenom. AlarmSet håller reda på sensorer i larm.
