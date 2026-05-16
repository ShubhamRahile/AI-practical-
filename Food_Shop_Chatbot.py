# Ritesh Food Shop Bot - Python 3.8 Compatible

def welcome():
    print("****** Welcome to Food Shop, I am Chatgpt created by Ritesh ******")
    print()

def info():
    global name
    name = input("Can I know your good name: ")
    print(f"Hey {name}! Good to see you here!!!")
    print("You are in the right place, I will help you book your dish and drinks.")
    print()

def menu():
    print('''Here is your menu with their prices:
1. Pizza       RS.200
2. Mango Juice RS.70
3. Apple Juice RS.80''')
    print()

def order(price, product):
    print(f"\nThank you for choosing {product}\n")
    print("Please give us some more information about you!!!!")
    
    mob = input("Enter your mobile number: ")
    add = input("Enter your address of delivery: ")
    
    print('''Choose payment mode:
1. Online
2. Cash on delivery''')
    
    pay = input("Select (1 or 2): ")
    paymode = "Cash on delivery" if pay == "2" else "Online"
    
    print(f"\n******* Here is the detail of your order *******\n")
    print(f"Customer Name     : {name}")
    print(f"Product name      : {product}")
    print(f"Price of product  : RS.{price}")
    print(f"Mode of payment   : {paymode}")
    print(f"Delivery Address  : {add}")
    print()
    
    confirm = input("Please confirm by pressing 1 else 0 to cancel: ")
    print()
    
    if confirm == "1":
        print("******* Your order is booked successfully *******")
        print(f"Customer Name     : {name}")
        print(f"Product name      : {product}")
        print(f"Price of product  : RS.{price}")
        print(f"Delivery Address  : {add}")
        print("\nThank you for your interest!!! Have a nice day!!!")
    else:
        print("***** Order cancelled. Thank you for visiting! *****")

def choice():
    print("Please select the product you wish to buy: ")
    selection = input("Product Name: ").lower()
    
    if selection == "pizza":
        order(200, "Pizza")
    elif selection == "mango juice":
        order(70, "Mango Juice")
    elif selection == "apple juice":
        order(80, "Apple Juice")
    else:
        print("You have not selected a valid product. Have a nice day!")

# --- Execution ---
welcome()
info()
menu()
choice()