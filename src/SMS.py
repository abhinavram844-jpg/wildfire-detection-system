"""
SMS.py — sends wildfire alerts by text message through Twilio.

All secrets and phone numbers are read from a .env file (never committed).
See .env.example for the variables you need.

Run this file directly to send a test alert:
    python3 src/SMS.py
"""

import os
from dotenv import load_dotenv
from twilio.rest import Client

load_dotenv()  # load variables from the .env file

client = Client(os.getenv("TWILIO_ACCOUNT_SID"), os.getenv("TWILIO_AUTH_TOKEN"))
FROM_NUMBER = os.getenv("TWILIO_FROM_NUMBER")   # your Twilio phone number
TO_NUMBER = os.getenv("ALERT_TO_NUMBER")        # who receives the alert


def send_alert(message):
    """Send an SMS alert and return its Twilio message ID."""
    sms = client.messages.create(body=message, from_=FROM_NUMBER, to=TO_NUMBER)
    return sms.sid


if __name__ == "__main__":
    print(send_alert("Test alert from the Wildfire Detection System"))
