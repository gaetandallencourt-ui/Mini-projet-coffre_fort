from flask import Flask, render_template_string
import pymysql
import sys

app = Flask(__name__)

# Configuration de la base de données
DB_CONFIG = {
    "user": "admin",
    "password": "admin",
    "host": "10.0.2.15",
    "port": 3306,
    "database": "recolte"
}

# Modèle HTML de la page
HTML_TEMPLATE = """
<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <meta http-equiv="refresh" content="5">
    <title>Vibration de la boîte</title>
    <style>
        body { font-family: Arial, sans-serif; margin: 40px; background-color: #f4f4f9; }
        h1 { color: #333; }
        table { border-collapse: collapse; width: 60%; background: white; box-shadow: 0 2px 5px rgba(0,0,0,0.1); }
        th, td { padding: 12px 15px; text-align: left; border-bottom: 1px solid #ddd; }
        th { background-color: #0056b3; color: white; }
        tr:hover { background-color: #f1f1f1; }
    </style>
</head>
<body>
    <h1>Vibration de la boîte</h1>
    <table>
        <thead>
            <tr>
                <th>Horodatage</th>
                <th>Valeur analogique</th>
            </tr>
        </thead>
        <tbody>
            {% for ligne in mesures %}
            <tr>
                <td>{{ ligne[0] }}</td>
                <td>{{ ligne[1] }}</td>
            </tr>
            {% else %}
            <tr>
                <td colspan="2">Aucune donnée enregistrée.</td>
            </tr>
            {% endfor %}
        </tbody>
    </table>
</body>
</html>
"""

def get_db_connection():
    try:
        return pymysql.connect(**DB_CONFIG)
    except pymysql.MySQLError as e:
        print(f"Erreur de connexion à MariaDB : {e}", file=sys.stderr)
        return None

@app.route("/")
def index():
    conn = get_db_connection()
    mesures = []
    if conn:
        with conn.cursor() as cursor:
            cursor.execute(
                "SELECT horodatage, valeur_analogique FROM vibration ORDER BY horodatage DESC LIMIT 50"
            )
            mesures = cursor.fetchall()
        conn.close()

    return render_template_string(HTML_TEMPLATE, mesures=mesures)

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000, debug=True)
