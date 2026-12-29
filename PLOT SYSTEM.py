import  sqlite3

#Connect  to Database
db =sqlite3.connect("plot_management.db")
cursor =db.cursor()

#Create Tenants Table
cursor.execute("""
CREATE TABLE IF NOT EXISTS tenants (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    name TEXT,
    phone TEXT,
    house TEXT,
    rent REAL,
    water REAL,
    internet REAL,
    service REAL,
    rent_paid REAL DEFAULT 0,
    water_paid REAL DEFAULT 0,
    internet_paid REAL DEFAULT 0,
    service_paid REAL DEFAULT 0
)
""")
db.commit ()

def add_tenant ():
    print("\n~~~~~~ REGISTER   TENANT  ~~~~~~~~~")

    name=input ("Tenant  Name:")
    phone=input ("Phone  Number:")
    house= input ("House  Number :")

    rent= float(input("Monthly  rent:"))
    water= float (input ("Water  bill:"))
    internet= float(input ("Internet  Bill:"))
    service= float (input ("Service  Charge:"))

    cursor.execute ("""
    INSERT INTOtenants
    (name, phone , house, rent, water,internet, service)
    VALUES(?,?,?,?,?,?,?)
    """, (name, phone, house, rent, water, internet, service))

    db.commit ()
    print ("Tenant  Registered  Successfully!")

    def view_tenants ():
        cursor.execute("SELECT *FROM tenants")
        tenants= cursor.fetchall ()

        print("\n===== TENANT   RECORDS =====")

        for t in tenants :
            print ("\n Tenant:" , t[1])
            print ("Phone :", t[2])
            print ("House :" , t[3])

            print("Rent balance:", t[4] -t[8])
            print ("Water  Balance :" , t[5] ,t[9])
            print ("Internet  balance:" ,t[6] - t[10])
            print ("Service Charge balance:"  ,t[7] - t[11])

            total =sum(t[i] -t[i+4] for i in range (4, 8))
            print ("TOTAL  BALANCE:" ,total)

            def record_payment ():
                print ("\n -----RECORD   PAYMENT--------")
                tenant_id =int (input("Enter  tenant  ID:"))

                cursor.execute (
                    "SELECT *FROMtenantsWHEREid=?" , (tenant_id,)
                )

                tenant= cursor.fetchone()

                if tenant is None:
                    print("Tenant  not  Found")
                    return

                print ("1.Rent")
                print ("2.Water")
                print ("3.Internet")
                print ("4. Service Charge")

                choice= input ("Select payment category:")
                amount= float (input("Enter amount paid:"))

                columns ={
                    "1": ("rent" , "rent_paid"),
                    "2":("water ", "water_paid"),
                    "3":("internet", "internet_paid"),
                    "4":("service" , "service_paid")


                }

                if choice not in  columns or amount <=0:
                    print("Invalid  payment  details!")
                    return

                charge, paid=columns[choice]

                cursor.execute(
                    f"SELECT {charge} ,{paid}FROMtenants WHEREid=?",
                    (tenant_id,)
                )

                due ,already_paid =cursor.fetchone ()

                if already_paid + amount > due:
                    print ("Payment  Exceeds  Oustanding  balance !")
                    return

                cursor.execute(
                    f"UPDATE  tenants SET{paid}={paid} +? WHERE  id=? ",
                    (amount, tenant_id)
                )

                db.commit ()
                print ("Payment  Recorded  Successfully!")

                def main () :
                    while True :
                        print ("\n============================================")
                        print(" PLOT  MANAGEMENT  SYSTEM")
                        print ("================================================")
                        print("1. Register  Tenant")
                        print("2. Record  Payment")
                        print ("4. Exit")

                        choice= input ("Enter Your  Choice:")
                        if choice =="1":
                            add_tenant ()
                        elif choice =="2":
                            view_tenants  ()
                        elif choice =="3":
                            record_payment ()
                        elif choice =="4":
                            print("Thank  You For using  The  System!")
                            break
                        else:
                            print("Invalid  Choice!")

                            main ()
                            db.close ()

                    



