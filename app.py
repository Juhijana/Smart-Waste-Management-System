from flask import Flask, render_template, redirect, flash
import subprocess
import json
import os


app = Flask(__name__, template_folder='frontend/templates', static_folder='frontend/static')
app.secret_key = 'secret123'

@app.route('/')
def home():
    return render_template('index.html')


@app.route('/dashboard')
def dashboard():
    try:
        base_dir = os.path.dirname(os.path.abspath(__file__))

        waste_path = os.path.join(base_dir, 'backend', 'waste_core.exe')
        lru_path = os.path.join(base_dir, 'backend', 'lru_cache.exe')
        graph_path = os.path.join(base_dir, 'backend', 'graph.exe')

        waste = subprocess.check_output([waste_path]).decode()
        bins = json.loads(waste)

        lru = subprocess.check_output([lru_path]).decode()
        graph = subprocess.check_output([graph_path]).decode()

    except Exception as e:
        bins = []
        lru = f"Error: {str(e)}"
        graph = "Error"

    return render_template('dashboard.html', bins=bins, lru=lru, graph=graph)


@app.route('/admin')
def admin():
    return render_template('admin.html')


@app.route('/alerts')
def alerts():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    waste_path = os.path.join(base_dir, 'backend', 'waste_core.exe')

    waste = subprocess.check_output([waste_path]).decode()
    bins = json.loads(waste)

    full_bins = [b for b in bins if b['level'] > 80]

    return render_template('alerts.html', bins=full_bins)


@app.route('/analytics')
def analytics():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    waste_path = os.path.join(base_dir, 'backend', 'waste_core.exe')

    waste = subprocess.check_output([waste_path]).decode()
    bins = json.loads(waste)

    total = sum(b['level'] for b in bins)
    avg = total // len(bins)
    max_bin = max(bins, key=lambda x: x['level'])

    return render_template('analytics.html', total=total, avg=avg, max_bin=max_bin)


@app.route('/route')
def route():
    base_dir = os.path.dirname(os.path.abspath(__file__))
    graph_path = os.path.join(base_dir, 'backend', 'graph.exe')

    graph = subprocess.check_output([graph_path]).decode()

    return render_template('route.html', graph=graph)


@app.route('/about')
def about():
    return render_template('about.html')


# 🔥 ADMIN ACTION ROUTES (MOVE HERE)
@app.route('/add_bin')
def add_bin():
    path = os.path.join(os.path.dirname(__file__), 'backend', 'waste_core.exe')
    subprocess.check_output([path, "add"])
    flash("✅ Bin Added Successfully!")
    return redirect('/admin')


@app.route('/remove_bin')
def remove_bin():
    path = os.path.join(os.path.dirname(__file__), 'backend', 'waste_core.exe')
    subprocess.check_output([path, "remove"])
    flash("❌ Bin Removed!")
    return redirect('/admin')


@app.route('/reset_system')
def reset_system():
    path = os.path.join(os.path.dirname(__file__), 'backend', 'waste_core.exe')
    subprocess.check_output([path, "reset"])
    flash("🔄 System Reset Done!")
    return redirect('/admin')


# ✅ ALWAYS LAST
if __name__ == '__main__':
    app.run(host="127.0.0.1", port=5001, debug=True)