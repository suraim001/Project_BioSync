void drawHealthPage()
{
    display.clearDisplay();

    drawStatusIcons();

    display.setCursor(0,0);

    display.println(
        "BioSync Watch");

    display.println(
        "--------------");

    if(ring.fingerPresent)
    {
        display.print("HR: ");
        display.println(
            ring.heartRate);

        display.print("SpO2: ");
        display.println(
            ring.spo2);

        display.print("Temp: ");
        display.println(
            ring.temperature,
            1);

        display.print("Q: ");
        display.println(
            ring.quality);
    }
    else
    {
        display.println(
            "Finger Removed");
    }

    display.print("BLE: ");

    if(status.bleConnected)
        display.println("OK");
    else
        display.println("LOST");

    display.display();
}