#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <fstream>
#include <memory>

using namespace std;

// ==================== 1. Doctor Class ====================
class Doctor
{
private:
    string doctorID;
    string name;
    string specialization;

public:
    Doctor(string id, string n, string spec)
    {
        doctorID = id;
        name = n;
        specialization = spec;
    }

    string getDoctorID() const { return doctorID; }
    string getName() const { return name; }
    string getSpecialization() const { return specialization; }

    void displayDoctor() const
    {
        cout << left << setw(12) << doctorID
             << setw(25) << name
             << setw(20) << specialization << "\n";
    }
};

// ==================== 2. Patient Class ====================
class Patient
{
private:
    string patientID;
    string name;
    string medicalHistory;

public:
    Patient(string id, string n, string history)
    {
        patientID = id;
        name = n;
        medicalHistory = history;
    }

    string getPatientID() const { return patientID; }
    string getName() const { return name; }
    string getMedicalHistory() const { return medicalHistory; }

    void displayPatient() const
    {
        cout << left << setw(12) << patientID
             << setw(25) << name
             << "History: " << medicalHistory << "\n";
    }
};

// ==================== 3. Appointment Class ====================
class Appointment
{
private:
    string appointmentID;
    string patientID;
    string doctorID;
    string timeSlot;

public:
    Appointment(string appID, string pID, string dID, string time)
    {
        appointmentID = appID;
        patientID = pID;
        doctorID = dID;
        timeSlot = time;
    }

    string getAppointmentID() const { return appointmentID; }
    string getPatientID() const { return patientID; }
    string getDoctorID() const { return doctorID; }
    string getTimeSlot() const { return timeSlot; }

    void displayAppointment(const vector<unique_ptr<Doctor>> &doctors, const vector<unique_ptr<Patient>> &patients) const
    {
        string docName = "Unknown";
        string patName = "Unknown";

        for (const auto &doc : doctors)
        {
            if (doc->getDoctorID() == doctorID)
            {
                docName = doc->getName();
                break;
            }
        }

        for (const auto &pat : patients)
        {
            if (pat->getPatientID() == patientID)
            {
                patName = pat->getName();
                break;
            }
        }

        cout << left << setw(10) << appointmentID
             << setw(20) << patName
             << setw(20) << docName
             << setw(15) << timeSlot << "\n";
    }
};

// ==================== 4. Clinic Management Class ====================
class ClinicManager
{
private:
    vector<unique_ptr<Doctor>> doctors;
    vector<unique_ptr<Patient>> patients;
    vector<unique_ptr<Appointment>> appointments;

    const string docFile = "doctors_db.txt";
    const string patFile = "patients_db.txt";
    const string appFile = "appointments_db.txt";

public:
    ClinicManager()
    {
        loadData();
    }

    ~ClinicManager()
    {
        saveData();
    }

    void loadData()
    {
        ifstream dIn(docFile);
        if (dIn)
        {
            string id, name, spec;
            while (getline(dIn, id, '|') && getline(dIn, name, '|') && getline(dIn, spec))
            {
                if (!id.empty())
                    doctors.push_back(make_unique<Doctor>(id, name, spec));
            }
            dIn.close();
        }

        ifstream pIn(patFile);
        if (pIn)
        {
            string id, name, history;
            while (getline(pIn, id, '|') && getline(pIn, name, '|') && getline(pIn, history))
            {
                if (!id.empty())
                    patients.push_back(make_unique<Patient>(id, name, history));
            }
            pIn.close();
        }

        ifstream aIn(appFile);
        if (aIn)
        {
            string appID, pID, dID, time;
            while (getline(aIn, appID, '|') && getline(aIn, pID, '|') && getline(aIn, dID, '|') && getline(aIn, time))
            {
                if (!appID.empty())
                    appointments.push_back(make_unique<Appointment>(appID, pID, dID, time));
            }
            aIn.close();
        }
    }

    void saveData()
    {
        ofstream dOut(docFile);
        for (const auto &doc : doctors)
        {
            dOut << doc->getDoctorID() << "|" << doc->getName() << "|" << doc->getSpecialization() << "\n";
        }
        dOut.close();

        ofstream pOut(patFile);
        for (const auto &pat : patients)
        {
            pOut << pat->getPatientID() << "|" << pat->getName() << "|" << pat->getMedicalHistory() << "\n";
        }
        pOut.close();

        ofstream aOut(appFile);
        for (const auto &app : appointments)
        {
            aOut << app->getAppointmentID() << "|" << app->getPatientID() << "|" << app->getDoctorID() << "|" << app->getTimeSlot() << "\n";
        }
        aOut.close();
    }

    void registerDoctor()
    {
        string id, name, spec;
        cout << "Enter Doctor ID (e.g., D1): ";
        cin >> id;
        cout << "Enter Doctor Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Specialization: ";
        getline(cin, spec);

        doctors.push_back(make_unique<Doctor>(id, name, spec));
        cout << "Doctor registered successfully.\n";
        saveData();
    }

    void registerPatient()
    {
        string id, name, history;
        cout << "Enter Patient ID (e.g., P1): ";
        cin >> id;
        cout << "Enter Patient Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Medical History/Symptoms: ";
        getline(cin, history);

        patients.push_back(make_unique<Patient>(id, name, history));
        cout << "Patient registered successfully.\n";
        saveData();
    }

    void bookAppointment()
    {
        string appID, pID, dID, timeSlot;
        cout << "Enter Appointment ID (e.g., A1): ";
        cin >> appID;
        cout << "Enter Patient ID: ";
        cin >> pID;
        cout << "Enter Doctor ID: ";
        cin >> dID;
        cout << "Enter Time Slot (e.g., 10:00-AM): ";
        cin >> timeSlot;

        for (const auto &app : appointments)
        {
            if (app->getDoctorID() == dID && app->getTimeSlot() == timeSlot)
            {
                cout << "[Error] This doctor is already booked at " << timeSlot << ".\n";
                return;
            }
        }

        appointments.push_back(make_unique<Appointment>(appID, pID, dID, timeSlot));
        cout << "Appointment booked successfully.\n";
        saveData();
    }

    void displayDoctors() const
    {
        if (doctors.empty())
        {
            cout << "No doctors registered.\n";
            return;
        }
        cout << "\n--- Registered Doctors ---\n";
        cout << left << setw(12) << "Doctor ID" << setw(25) << "Name" << setw(20) << "Specialization" << "\n";
        cout << "---------------------------------------------------------\n";
        for (const auto &doc : doctors)
            doc->displayDoctor();
    }

    void displayPatients() const
    {
        if (patients.empty())
        {
            cout << "No patients registered.\n";
            return;
        }
        cout << "\n--- Registered Patients ---\n";
        cout << left << setw(12) << "Patient ID" << setw(25) << "Name" << "Medical Details\n";
        cout << "---------------------------------------------------------\n";
        for (const auto &pat : patients)
            pat->displayPatient();
    }

    void displayAppointments() const
    {
        if (appointments.empty())
        {
            cout << "No appointments booked.\n";
            return;
        }
        cout << "\n--- Appointment Schedule ---\n";
        cout << left << setw(10) << "App ID" << setw(20) << "Patient Name" << setw(20) << "Doctor Name" << setw(15) << "Time Slot" << "\n";
        cout << "---------------------------------------------------------\n";
        for (const auto &app : appointments)
        {
            app->displayAppointment(doctors, patients);
        }
    }
};

// ==================== 5. Main Function ====================
int main()
{
    ClinicManager clinic;
    int choice;

    while (true)
    {
        cout << "\n=== Clinic Management System ===\n"
             << "1. Register New Doctor\n"
             << "2. Register New Patient\n"
             << "3. Book an Appointment\n"
             << "4. View All Doctors\n"
             << "5. View All Patients\n"
             << "6. View Appointment Schedule\n"
             << "7. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        if (choice == 7)
        {
            cout << "Exiting system. All records saved.\n";
            break;
        }

        switch (choice)
        {
        case 1:
            clinic.registerDoctor();
            break;
        case 2:
            clinic.registerPatient();
            break;
        case 3:
            clinic.bookAppointment();
            break;
        case 4:
            clinic.displayDoctors();
            break;
        case 5:
            clinic.displayPatients();
            break;
        case 6:
            clinic.displayAppointments();
            break;
        default:
            cout << "[Error] Invalid selection! Try again.\n";
        }
    }
    return 0;
}