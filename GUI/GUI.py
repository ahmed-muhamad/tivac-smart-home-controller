import ttkbootstrap as ttk
import serial, threading
import time, datetime
from tkinter import Listbox, END, messagebox


class UART_GUI:
    def __init__(self):
        # UART Setup
        COM_PORT = 'COM6'
        BAUD_RATE = 9600

        # Initialize serial connection
        try:
            self.uart_listener = serial.Serial(port=COM_PORT, baudrate=BAUD_RATE, timeout=1)
            print(f"Connected to {COM_PORT} at {BAUD_RATE} baud rate.")
        except Exception as e:
            print(f"Error: {e}")
            messagebox.showerror("Error", f"Could not connect to {COM_PORT}. Please check the connection.")
            #return
        
        # Create the main window with a dark theme
        self.window = ttk.Window(themename='darkly')
        self.window.title("Tiva-C GUI")
        self.window.geometry("900x700")  # Set the window size (width x height)

        # Add a label with a theme
        label = ttk.Label(self.window, text="Tiva-C GUI", font=("Arial", 14))
        label.pack(pady=20)

        # Create a main frame to hold the layout
        main_frame = ttk.Frame(self.window)
        main_frame.pack(fill="both", expand=True, padx=10, pady=10)

        # Left frame for the door times listbox
        left_frame = ttk.Frame(main_frame)
        left_frame.pack(side="left", fill="y", padx=10, pady=10)

        door_times_label = ttk.Label(left_frame, text="Door Times: ", font=("Arial", 12))
        door_times_label.pack(pady=(10, 5))

        self.door_times_listbox = Listbox(left_frame, height=20, width=40)
        self.door_times_listbox.pack(pady=10, fill="y", expand=True)

        # Right frame for everything else
        right_frame = ttk.Frame(main_frame)
        right_frame.pack(side="left", fill="both", expand=True, padx=10, pady=10)

        # Define a custom style for the buttons
        self.button_style = ttk.Style()
        self.button_style.configure("LargeButton.TButton", font=("Arial", 12), padding=10)

        # Make the switch button bigger with the custom style
        self.switch = ttk.Button(right_frame, text="⚪             ", style="LargeButton.TButton", command=self.toggle_led)
        self.switch.config(width=15)  # Adjust width only
        self.switch.pack(pady=(20, 100), side="bottom")
        self.switch_state = False

        # Make the plug button bigger with the custom style
        self.plug = ttk.Button(right_frame, text="OFF", bootstyle="secondary", style="LargeButton.TButton", command=self.toggle_plug)
        self.plug.config(width=15)  # Adjust width only
        self.plug.pack(pady=20, side="bottom")
        self.plug_state = False

        self.door_label = ttk.Label(right_frame, text="Door Status: Open", font=("Arial", 14))
        self.door_label.pack(pady=(100, 0))

        self.temp_label = ttk.Label(right_frame, text="Temperature: 20", font=("Arial", 14))
        self.temp_label.pack(pady=20)

        self.fire_label = ttk.Label(right_frame, text="", font=("Arial", 14), foreground="red")
        self.fire_label.pack(pady=(100, 0))

        # Create a thread to listen for UART data
        self.uart_thread = threading.Thread(target=self.uart_listen, daemon=True)
        self.uart_thread.start()

        # Run the application
        self.window.mainloop()

    # Function to send data
    def send_data(self, data):
        self.uart_listener.write(data.encode())  # Send data as bytes

    def uart_listen(self):
        while True:
            if self.uart_listener.in_waiting > 0:  # Check if data is available to read
                data = self.uart_listener.read(self.uart_listener.in_waiting).decode()  # Read all available data
                print(data)
                time.sleep(0.01)
                if "door" in data:
                    state = "Open" if "open" in data else "Closed"
                    self.update_door(state)
                elif "temp" in data:
                    temp = data.split()[-1]
                    self.update_temp(temp)
    
    def update_door(self, state):
        self.door_label.config(text=f"Door Status: {state}")
        now = datetime.datetime.now().strftime("%d/%m/%Y, %H:%M:%S")

        # Ensure the listbox is not empty
        if self.door_times_listbox.size() > 0:
            last_item = self.door_times_listbox.get(self.door_times_listbox.size() - 1)
            last_state = "Open" if "Open" in last_item else "Closed"

            # Only add a new entry if the state has changed
            if last_state != state:
                now = datetime.datetime.now().strftime("%d/%m/%Y, %H:%M:%S")
                self.door_times_listbox.insert(END, f"{state}, {now}")
        else:  
            # If the listbox is empty, just add the first entry
            now = datetime.datetime.now().strftime("%d/%m/%Y, %H:%M:%S")
            self.door_times_listbox.insert(END, f"{state}, {now}")
        
        # Auto scroll to the bottom
        self.door_times_listbox.see(END)  

    def update_temp(self, temp):
        self.temp_label.config(text=f"Temperature: {temp}")
        if float(temp) > 30.0:
            self.fire_label.config(text="!!!! FIRE !!!!")
        else:
            self.fire_label.config(text="")

    def toggle_led(self):
        # Toggle the switch state
        if self.switch_state:
            self.switch.config(text="⚪             ")  # Set OFF style
            self.send_data('0')
        else:
            self.switch.config(text="             ⚪")  # Set OFF style
            self.send_data('1')
        self.switch_state = not self.switch_state

    def toggle_plug(self):
        # Toggle the plug state
        if self.plug_state:
            self.plug.config(text="OFF", bootstyle="secondary", style = "LargeButton.TButton")  # Set OFF style
            self.send_data('a')
        else:
            self.plug.config(text="ON", bootstyle="success", style = "LargeButton.TButton")  # Set ON style
            self.send_data('b')
        self.plug_state = not self.plug_state

if __name__ == "__main__":
    gui = UART_GUI()
